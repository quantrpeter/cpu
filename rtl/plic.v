// -----------------------------------------------------------------------------
// plic.v -- Platform-Level Interrupt Controller, SiFive-compatible layout
//           (own design; protocol verified against irq-sifive-plic.c)
//
// Register map (offsets from PLIC base):
//   0x000000 + 4*i   priority[i]        (32-bit RW; 0 = masked)
//   0x002000 + 4*w   enable[ctx0] word w (32-bit RW bitmap of hwirqs)
//   0x200000 + 0x00  threshold (ctx0)   (32-bit RW)
//   0x200000 + 0x04  claim/complete (ctx0)
//                     read  -> id of highest-priority firing source (0=none)
//                     write -> complete (id)
//
// A source fires when: pending[i] && enable[i] && priority[i] > threshold
//                      && !in_service[i].
// Lowest source id wins ties (the Linux driver sets all priorities to 1, so
// ties are the normal case; with a single source this is moot).
// -----------------------------------------------------------------------------
`include "params.vh"

module plic #(
    parameter integer N_SOURCES = `N_SOURCES
)(
    input  wire        clk,
    input  wire        rst_n,

    // Bus
    output wire        mem_rvalid,
    input  wire [31:0] mem_addr,
    input  wire        mem_req,
    input  wire        mem_we,
    input  wire [3:0]  mem_wstrb,
    input  wire [31:0] mem_wdata,
    output wire [31:0] mem_rdata,

    // Level-triggered interrupt sources (index = hwirq; source 0 unused)
    input  wire [N_SOURCES-1:0] irq_sources,

    // To the hart (mip.MEIP)
    output wire        meip
);

    reg [31:0] priority_reg [0:N_SOURCES-1];
    reg [31:0] enable_reg;          // context 0, word 0 (hwirqs 0..31)
    reg [31:0] threshold_reg;
    reg [N_SOURCES-1:0] in_service;

    integer i;

    // ------------------------------------------------------------------
    // Fire computation + claim id (lowest firing source)
    // ------------------------------------------------------------------
    reg [N_SOURCES-1:0] fire;
    reg [4:0] claim_id;
    always @(*) begin
        claim_id = 5'd0;
        for (i = 1; i < N_SOURCES; i = i + 1) begin
            fire[i] = irq_sources[i] && enable_reg[i] &&
                      (priority_reg[i] > threshold_reg) && !in_service[i];
            if (fire[i] && (claim_id == 5'd0))
                claim_id = i[4:0];
        end
        fire[0] = 1'b0;
    end

    assign meip = |fire;

    // ------------------------------------------------------------------
    // Address decode
    //   offset < 0x080        : priority[off/4]
    //   0x2000 .. 0x2003      : enable word 0
    //   0x200000 .. 0x200003  : threshold
    //   0x200004 .. 0x200007  : claim/complete
    // ------------------------------------------------------------------
    wire [21:0] offset = mem_addr[21:0];
    // Chip select: only the 0x0C00_0000 window belongs to the PLIC.  Without
    // this, a RAM write whose addr[21:0] matches a register offset (e.g.
    // 0x8000_0010 -> priority[4]) would corrupt PLIC state.
    wire cs = (mem_addr[31:22] == 10'h030);       // `BASE_PLIC page
    wire        bus_rd = mem_req && !mem_we && cs;
    wire        bus_wr = mem_req &&  mem_we && cs;

    wire        is_prio   = (offset < 22'h000080);
    wire [4:0] prio_idx  = offset[6:2];
    wire        is_enable = (offset >= 22'h002000) && (offset < 22'h002080);
    wire        ena_word  = offset[7:2] == 6'd0;      // only word 0 exists
    wire        is_thresh = (offset >= 22'h200000) && (offset < 22'h200004);
    wire        is_claim  = (offset >= 22'h200004) && (offset < 22'h200008);

    // ------------------------------------------------------------------
    // Read mux
    // ------------------------------------------------------------------
    reg [31:0] rdata;
    always @(*) begin
        rdata = 32'd0;
        if (is_prio)        rdata = priority_reg[prio_idx];
        else if (is_enable && ena_word)
                            rdata = enable_reg;
        else if (is_thresh) rdata = threshold_reg;
        else if (is_claim)  rdata = {27'd0, claim_id};
    end
    assign mem_rdata = bus_rd ? rdata : 32'd0;
    assign mem_rvalid = bus_rd;

    // ------------------------------------------------------------------
    // Writes
    // ------------------------------------------------------------------
    wire        claim_wr_id_ok = bus_wr && is_claim &&
                                 (mem_wdata != 32'd0) && (mem_wdata < N_SOURCES);
    wire [4:0]  claim_wr_id    = mem_wdata[4:0];

    always @(posedge clk) begin
        if (!rst_n) begin
            enable_reg    <= 32'd0;
            threshold_reg <= 32'd0;
            in_service    <= {N_SOURCES{1'b0}};
            for (i = 0; i < N_SOURCES; i = i + 1)
                priority_reg[i] <= 32'd0;
        end else begin
            if (bus_wr) begin
                if (is_prio)
                    priority_reg[prio_idx] <= mem_wdata;
                else if (is_enable && ena_word)
                    enable_reg <= mem_wdata;
                else if (is_thresh)
                    threshold_reg <= mem_wdata;
            end
            // claim read: mark the claimed source in-service
            if (bus_rd && is_claim && (claim_id != 5'd0))
                in_service[claim_id] <= 1'b1;
            // claim write: complete
            if (claim_wr_id_ok)
                in_service[claim_wr_id] <= 1'b0;
        end
    end

endmodule
