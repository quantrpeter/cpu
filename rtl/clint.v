// -----------------------------------------------------------------------------
// clint.v -- Core-Local Interruptor (own design, QEMU-virt compatible layout)
//
//   +0x0000      msip      (32-bit RW, software interrupt for hart 0)
//   +0x4000      mtimecmp  (32-bit lo; +0x4004 hi)
//   +0xBFF8      mtime     (64-bit RO counter; hi word at +0xBFFC)
//
// mtime increments once every `MTIME_INC` cpu cycles (see params.vh).  The
// DTB advertises timebase-frequency consistent with that rate.
// Bus protocol: combinational reads, writes committed on the clock edge.
// -----------------------------------------------------------------------------
`include "params.vh"

module clint (
    input  wire        clk,
    input  wire        rst_n,

    output wire        mem_rvalid,
    input  wire [31:0] mem_addr,
    input  wire        mem_req,
    input  wire        mem_we,
    input  wire [3:0]  mem_wstrb,
    input  wire [31:0] mem_wdata,
    output wire [31:0] mem_rdata,

    output wire        msip,
    output wire        mtip,
    output wire [63:0] mtime
);

    reg [31:0] msip_reg;
    reg [63:0] mtimecmp;
    reg [63:0] mtime_cnt;
    reg [15:0] tick_div;                  // prescaler for mtime increment

    assign msip  = msip_reg[0];
    assign mtime = mtime_cnt;
    assign mtip  = (mtime_cnt >= mtimecmp);

    // ------------------------------------------------------------------
    // Bus read (combinational mux on byte offset within the 64K region)
    // ------------------------------------------------------------------
    wire [15:0] offset = mem_addr[15:0];  // byte offset within the CLINT page
    // Chip select: only the 0x0200_0000 page belongs to the CLINT.  Without
    // this, a RAM write whose addr[15:0] happens to match (e.g. 0x8000_4000
    // -> mtimecmp) would corrupt CLINT state.
    wire cs = (mem_addr[31:16] == 16'h0200);      // `BASE_CLINT page

    reg [31:0] rdata;
    always @(*) begin
        case (offset)
            16'h0000: rdata = msip_reg;
            16'hBFF8: rdata = mtime_cnt[31:0];
            16'hBFFC: rdata = mtime_cnt[63:32];
            16'h4000: rdata = mtimecmp[31:0];
            16'h4004: rdata = mtimecmp[63:32];
            default:  rdata = 32'd0;
        endcase
    end
    assign mem_rdata = (mem_req && !mem_we && cs) ? rdata : 32'd0;
    assign mem_rvalid = mem_req && !mem_we && cs;

    // ------------------------------------------------------------------
    // Sequential: mtime counter + register writes
    // ------------------------------------------------------------------
    always @(posedge clk) begin
        if (!rst_n) begin
            msip_reg  <= 32'd0;
            mtimecmp  <= 64'hFFFF_FFFF_FFFF_FFFF;
            mtime_cnt <= 64'd0;
            tick_div  <= 16'd0;
        end else begin
            // mtime prescaler
            if (tick_div == `CLINT_mtime_inc - 1) begin
                tick_div  <= 16'd0;
                mtime_cnt <= mtime_cnt + 64'd1;
            end else begin
                tick_div <= tick_div + 16'd1;
            end

            // writes (word granularity; byte strobes merged for RAM-like regs)
            if (mem_req && mem_we && cs) begin
                case (offset)
                    16'h0000: msip_reg[7:0] <= mem_wdata[7:0];  // hartid 0 only
                    16'h4000: mtimecmp[31:0]  <= mem_wdata;
                    16'h4004: mtimecmp[63:32] <= mem_wdata;
                    default: ;
                endcase
            end
        end
    end

endmodule
