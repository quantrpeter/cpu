// -----------------------------------------------------------------------------
// uart16550.v -- 16550-compatible UART (own design, no baud timing)
//
// Register map (byte offsets; bus is 32-bit with byte strobes, the CPU puts
// the word-aligned base on the bus and indicates the accessed lane via
// mem_wstrb (writes) / mem_be (reads)):
//
//   0  RBR (read, pops) / THR (write)   -- DLL when DLAB=1
//   1  IER [3:0] RW, [7:4] read 0       -- DLH when DLAB=1
//   2  IIR (read)                       -- FCR (write)
//   3  LCR (RW; bit7 = DLAB)
//   4  MCR (RW; bit4 = LOOP: TX feeds RX)
//   5  LSR (RO: DR/THRE/TEMT)
//   6  MSR (RO: 0)
//   7  SCR (RW)
//
// Model choices (simplest that satisfies the Linux 8250 driver):
//   * 16-byte RX FIFO; external push via rx_stb_in/rx_byte_in (backpressure:
//     rx_full output).
//   * 16-byte TX FIFO draining one byte per clock to tx_byte_out/tx_stb_out.
//   * No line errors ever -> IIR is only 0x01 (none) / 0x02 (THRE) / 0x04 (RDI).
//   * Divisor latches stored but functionally ignored (no baud generator).
//   * FCR write bit0 enables FIFO mode (IIR[7:6] = 11); bit1/2 flush RX/TX.
// -----------------------------------------------------------------------------
`include "params.vh"

module uart16550 (
    input  wire        clk,
    input  wire        rst_n,

    // Bus
    output wire        mem_rvalid,
    input  wire [31:0] mem_addr,
    input  wire        mem_req,
    input  wire        mem_we,
    input  wire [3:0]  mem_wstrb,
    input  wire [31:0] mem_wdata,
    input  wire [3:0]  mem_be,
    output wire [31:0] mem_rdata,

    // External RX input (from simulation stdin)
    input  wire        rx_stb_in,
    input  wire [7:0]  rx_byte_in,
    output wire        rx_full,

    // TX output (to simulation stdout)
    output wire        tx_stb_out,
    output wire [7:0]  tx_byte_out,

    // Interrupt line (to PLIC)
    output wire        irq
);

    localparam [4:0] DEPTH = `UART_FIFO_DEPTH;

    // ------------------------------------------------------------------
    // Register file
    // ------------------------------------------------------------------
    reg [3:0] ier;
    reg [7:0] lcr, mcr, scr, dll_lo, dll_hi;
    reg       fifo_en;

    wire dlab = lcr[7];

    // ------------------------------------------------------------------
    // Write decode (per byte lane)
    // ------------------------------------------------------------------
    wire win1 = mem_addr[2];                       // 1 -> registers 4..7
    // Chip select: only the 0x1000_0000 page belongs to this UART.  Without
    // this, ANY bus write in the SoC (e.g. to RAM) would push the TX FIFO,
    // clobber the register file (lcr/mcr/ier/scr/fcr) and pop the RX FIFO.
    wire cs   = (mem_addr[31:16] == 16'h1000);     // `BASE_UART page
    wire bus_wr = mem_req && mem_we && cs;

    wire wr_r0 = bus_wr && !win1 && mem_wstrb[0];  // THR / DLL
    wire wr_r1 = bus_wr && !win1 && mem_wstrb[1];  // IER / DLH
    wire wr_r2 = bus_wr && !win1 && mem_wstrb[2];  // FCR
    wire wr_r3 = bus_wr && !win1 && mem_wstrb[3];  // LCR
    wire wr_r4 = bus_wr &&  win1 && mem_wstrb[0];  // MCR
    wire wr_r7 = bus_wr &&  win1 && mem_wstrb[3];  // SCR

    wire [7:0] fcr_w = mem_wdata[23:16];
    wire       fcr_clr_rx = wr_r2 && fcr_w[1];
    wire       fcr_clr_tx = wr_r2 && fcr_w[2];
    wire       fcr_en_w   = wr_r2 && fcr_w[0];

    // ------------------------------------------------------------------
    // TX FIFO
    // ------------------------------------------------------------------
    reg [7:0] txf [0:DEPTH-1];
    reg [3:0] tx_head, tx_tail;
    reg [4:0] tx_count;

    wire thr_push   = wr_r0 && !dlab && (tx_count != DEPTH);
    wire tx_pop     = (tx_count != 5'd0);
    wire tx_idle    = (tx_count == 5'd0);

    assign tx_stb_out = tx_pop;
    assign tx_byte_out = txf[tx_tail];

    // ------------------------------------------------------------------
    // RX FIFO
    // ------------------------------------------------------------------
    reg [7:0] rxf [0:DEPTH-1];
    reg [3:0] rx_head, rx_tail;
    reg [4:0] rx_count;

    wire rx_push_ext = rx_stb_in && (rx_count != DEPTH);
    wire rx_push_lp  = thr_push && mcr[4] && (rx_count != DEPTH);  // loopback
    wire rbr_pop     = mem_req && !mem_we && cs && !win1 && !dlab &&
                       mem_be[0] && (rx_count != 5'd0);
    wire rx_nonempty = (rx_count != 5'd0);

    assign rx_full = (rx_count == DEPTH);

    // ------------------------------------------------------------------
    // LSR / IIR / interrupt
    // ------------------------------------------------------------------
    wire [7:0] lsr_val = {1'b0, tx_idle, tx_idle, 4'b0000, rx_nonempty};
    //                     FIFOE=0  TEMT    THRE    BI/FE/PE/OE=0   DR

    wire [2:0] iir_cause = (rx_nonempty && ier[0]) ? 3'b010 :   // RDI  (0x04)
                           tx_idle && ier[1]       ? 3'b001 :   // THRE (0x02)
                           3'b000;                                 // none (0x01)
    wire [7:0] iir_val = {fifo_en ? 2'b11 : 2'b00, 2'b00, iir_cause,
                          (iir_cause == 3'b000)};

    // No line-status errors and no modem lines in this model.
    assign irq = (ier[0] && rx_nonempty) || (ier[1] && tx_idle);

    // ------------------------------------------------------------------
    // Read mux: assemble the 4 byte lanes of the addressed window
    // ------------------------------------------------------------------
    wire [7:0] lane0_w0 = dlab ? dll_lo : rxf[rx_tail];   // RBR / DLL
    wire [7:0] lane1_w0 = dlab ? dll_hi : {4'b0000, ier};// IER / DLH
    wire [7:0] lane3_w1 = scr;

    assign mem_rdata = win1 ? {lane3_w1, 8'd00, lsr_val, mcr}
                            : {lcr, iir_val, lane1_w0, lane0_w0};
    assign mem_rvalid = mem_req && !mem_we && cs;

    // ------------------------------------------------------------------
    // Sequential
    // ------------------------------------------------------------------
    integer l;
    always @(posedge clk) begin
        if (!rst_n) begin
            ier <= 4'd0; lcr <= 8'd0; mcr <= 8'd0; scr <= 8'd0;
            dll_lo <= 8'd0; dll_hi <= 8'd0; fifo_en <= 1'b0;
            tx_head <= 4'd0; tx_tail <= 4'd0; tx_count <= 5'd0;
            rx_head <= 4'd0; rx_tail <= 4'd0; rx_count <= 5'd0;
        end else begin
            // ---- RX FIFO ----
            if (fcr_clr_rx) begin
                rx_head <= 4'd0; rx_tail <= 4'd0; rx_count <= 5'd0;
            end else begin
                if (rx_push_ext) begin
                    rxf[rx_head] <= rx_byte_in;
                    rx_head <= rx_head + 4'd1;
                end
                if (rx_push_lp && !rx_push_ext) begin
                    rxf[rx_head] <= mem_wdata[7:0];      // loopback: THR byte
                    rx_head <= rx_head + 4'd1;
                end
                if (rbr_pop)
                    rx_tail <= rx_tail + 4'd1;
                rx_count <= rx_count + {4'd0, rx_push_ext | rx_push_lp}
                                - {4'd0, rbr_pop};
            end

            // ---- TX FIFO ----
            if (fcr_clr_tx) begin
                tx_head <= 4'd0; tx_tail <= 4'd0; tx_count <= 5'd0;
            end else begin
                if (thr_push) begin
                    txf[tx_head] <= mem_wdata[7:0];
                    tx_head <= tx_head + 4'd1;
                end
                if (tx_pop)
                    tx_tail <= tx_tail + 4'd1;
                tx_count <= tx_count + {4'd0, thr_push} - {4'd0, tx_pop};
            end

            // ---- register writes (byte lanes) ----
            for (l = 0; l < 4; l = l + 1) begin
                if (bus_wr && mem_wstrb[l]) begin
                    case ({win1, l[1:0]})
                        3'd0: if (dlab) dll_lo <= mem_wdata[7:0];
                              // (THR handled above via thr_push)
                        3'd1: if (dlab) dll_hi <= mem_wdata[15:8];
                              else      ier <= mem_wdata[11:8];
                        3'd2: if (fcr_en_w) fifo_en <= 1'b1;
                              // FCR side effects handled above
                        3'd3: lcr   <= mem_wdata[31:24];
                        3'd4: mcr   <= mem_wdata[7:0];
                        3'd7: scr   <= mem_wdata[31:24];
                        default: ;
                    endcase
                end
            end
        end
    end

endmodule
