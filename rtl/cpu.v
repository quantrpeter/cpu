// -----------------------------------------------------------------------------
// cpu.v -- RV32IMA single-issue core (own design, for Verilator simulation)
//
//  * RV32I base + M (mul single-cycle, div/rem combinational) + A (LR/SC/AMO)
//  * No C / no F / no D.  Kernel built with CONFIG_RISCV_ISA_C=n, FPU=n.
//  * Privilege: Machine + User only.  Traps -> M-mode via mtvec (direct).
//  * Unaligned loads/stores handled natively (byte-addressable memory).
//  * PMP not implemented -> accessing a PMP CSR raises illegal-instruction
//    (Linux head.S probes PMP and skips via its trap handler).
//  * fence / fence.i / wfi are NOPs (no caches, no power management).
//
// NOTE: div/rem/mul use Verilog arithmetic operators (behavioral).  This is
// fine and simplest for Verilator simulation; for FPGA synthesis one would
// swap in an iterative divider.
// -----------------------------------------------------------------------------
`include "params.vh"

module cpu (
    input  wire        clk,
    input  wire        rst_n,

    // Memory / MMIO bus (single outstanding, combinational read)
    output wire        mem_req,
    output wire [31:0] mem_addr,
    output wire        mem_we,
    output wire [3:0]  mem_wstrb,
    output wire [31:0] mem_wdata,
    output wire [3:0]  mem_be,      // read byte-enable (lanes the load needs)
    input  wire        mem_rvalid,
    input  wire [31:0] mem_rdata,

    // Interrupts / time
    input  wire        msip,          // CLINT software interrupt
    input  wire        mtip,          // CLINT timer interrupt
    input  wire        meip,          // PLIC external interrupt
    input  wire [63:0] mtime,         // CLINT 64-bit mtime

    // Boot-time register init (RISC-V boot ABI: a0=hartid, a1=DTB pointer)
    input  wire [31:0] boot_a0,
    input  wire [31:0] boot_a1,

    output wire        debug_finish   // pulsed to end simulation
);

    localparam PRIV_U = 2'd0;
    localparam PRIV_M = 2'd3;          // matches standard MPP encoding (0=U, 3=M)

    // ------------------------------------------------------------------
    // Register file.  NOTE: x[] is written from the main FSM sequential
    // block below (single driver).  x0 is hardwired to zero: reads are
    // forced to 0 (see rs1_val/rs2_val) and writes to x0 are ignored.
    // ------------------------------------------------------------------
    reg [31:0] x [0:31];
    integer ri;

    // ------------------------------------------------------------------
    // Program counter & instruction register
    // ------------------------------------------------------------------
    reg [31:0] pc;
    reg [31:0] instr;

    // ------------------------------------------------------------------
    // Decode fields
    // ------------------------------------------------------------------
    wire [6:0] opcode = instr[6:0];
    wire [4:0] rd     = instr[11:7];
    wire [2:0] f3     = instr[14:12];
    wire [4:0] rs1    = instr[19:15];
    wire [4:0] rs2    = instr[24:20];
    wire [6:0] f7     = instr[31:25];

    wire [31:0] rs1_val = (rs1 == 5'd0) ? 32'd0 : x[rs1];
    wire [31:0] rs2_val = (rs2 == 5'd0) ? 32'd0 : x[rs2];

    // Immediates
    wire [31:0] imm_i = {{20{instr[31]}}, instr[31:20]};
    wire [31:0] imm_s = {{20{instr[31]}}, instr[31:25], instr[11:7]};
    wire [31:0] imm_b = {{19{instr[31]}}, instr[31], instr[7], instr[30:25], instr[11:8], 1'b0};
    wire [31:0] imm_u = {instr[31:12], 12'd0};
    wire [31:0] imm_j = {{11{instr[31]}}, instr[31], instr[19:12], instr[20], instr[30:21], 1'b0};

    // ------------------------------------------------------------------
    // ALU (combinational) for OP / OP-IMM / LUI / AUIPC
    // ------------------------------------------------------------------
    reg [31:0] alu_res;
    // Arithmetic-shift helper wires.  NOTE: Verilator 5.020 miscompiles an
    // inline $signed(x) >>> s inside a ternary whose other branch is
    // unsigned (it degrades the arithmetic shift to a logical one and can
    // corrupt neighbouring case arms).  Hoisting the >>> into a named wire
    // evaluates correctly, so the ALU case below only muxes these wires.
    wire [31:0] sra_imm_c = $signed(rs1_val) >>> imm_i[4:0];
    wire [31:0] srl_imm_c =          rs1_val      >>  imm_i[4:0];
    wire [31:0] sra_reg_c = $signed(rs1_val) >>> rs2_val[4:0];
    wire [31:0] srl_reg_c =          rs1_val      >>  rs2_val[4:0];
    always @(*) begin
        alu_res = 32'd0;
        case (opcode)
            7'b0110111: alu_res = imm_u;                       // lui
            7'b0010111: alu_res = pc + imm_u;                  // auipc
            7'b0010011: begin                                  // op-imm
                case (f3)
                    3'b000: alu_res = rs1_val + imm_i;
                    3'b001: alu_res = rs1_val << imm_i[4:0];
                    3'b010: alu_res = ($signed(rs1_val) < $signed(imm_i)) ? 32'd1 : 32'd0;
                    3'b011: alu_res = (rs1_val < imm_i) ? 32'd1 : 32'd0;
                    3'b100: alu_res = rs1_val ^ imm_i;
                    3'b101: alu_res = f7[5] ? sra_imm_c : srl_imm_c;
                    3'b110: alu_res = rs1_val | imm_i;
                    3'b111: alu_res = rs1_val & imm_i;
                endcase
            end
            7'b0110011: begin                                  // op (reg)
                case (f3)
                    3'b000: alu_res = f7[5] ? (rs1_val - rs2_val) : (rs1_val + rs2_val);
                    3'b001: alu_res = rs1_val << rs2_val[4:0];
                    3'b010: alu_res = ($signed(rs1_val) < $signed(rs2_val)) ? 32'd1 : 32'd0;
                    3'b011: alu_res = (rs1_val < rs2_val) ? 32'd1 : 32'd0;
                    3'b100: alu_res = rs1_val ^ rs2_val;
                    3'b101: alu_res = f7[5] ? sra_reg_c : srl_reg_c;
                    3'b110: alu_res = rs1_val | rs2_val;
                    3'b111: alu_res = rs1_val & rs2_val;
                endcase
            end
            default: alu_res = 32'd0;
        endcase
    end

    // ------------------------------------------------------------------
    // M extension: multiply (64-bit products, take needed halves)
    // ------------------------------------------------------------------
    wire        is_m_ext = (opcode == 7'b0110011) && (f7 == 7'b0000001);
    wire [63:0] mul_uu = {32'd0, rs1_val} * {32'd0, rs2_val};
    wire [63:0] mul_ss = {{32{rs1_val[31]}}, rs1_val} * {{32{rs2_val[31]}}, rs2_val};
    wire [63:0] mul_sh = {{32{rs1_val[31]}}, rs1_val} * {32'd0, rs2_val};

    // ------------------------------------------------------------------
    // M extension: divide / remainder (with RISC-V edge-case semantics)
    // ------------------------------------------------------------------
    wire [31:0] divu_res = (rs2_val == 32'd0) ? 32'hFFFF_FFFF : (rs1_val / rs2_val);
    wire [31:0] remu_res = (rs2_val == 32'd0) ? rs1_val        : (rs1_val % rs2_val);
    reg  [31:0] div_s_res, rem_s_res;
    always @(*) begin
        if (rs2_val == 32'd0) begin
            div_s_res = 32'hFFFF_FFFF;
            rem_s_res = rs1_val;
        end else if ((rs1_val == 32'h8000_0000) && (rs2_val == 32'hFFFF_FFFF)) begin
            div_s_res = 32'h8000_0000;   // INT_MIN / -1 wraps to INT_MIN
            rem_s_res = 32'd0;
        end else begin
            div_s_res = $signed(rs1_val) / $signed(rs2_val);
            rem_s_res = $signed(rs1_val) % $signed(rs2_val);
        end
    end

    reg [31:0] mld_res;
    always @(*) begin
        case (f3)
            3'b000: mld_res = mul_uu[31:0];   // mul
            3'b001: mld_res = mul_ss[63:32];  // mulh
            3'b010: mld_res = mul_sh[63:32];  // mulhsu
            3'b011: mld_res = mul_uu[63:32];  // mulhu
            3'b100: mld_res = div_s_res;      // div
            3'b101: mld_res = divu_res;       // divu
            3'b110: mld_res = rem_s_res;      // rem
            3'b111: mld_res = remu_res;       // remu
        endcase
    end

    // ------------------------------------------------------------------
    // Control & status registers (M-mode)
    // ------------------------------------------------------------------
    reg [31:0] mstatus, mie, mtvec, mscratch, mepc, mcause, mtval;
    reg [31:0] medeleg, mideleg, mcounteren;
    reg [1:0]  priv_mode;              // 0 = U, 3 = M (matches MPP encoding)

    // mstatus field helpers
    wire       mstatus_MIE  = mstatus[3];
    wire       mstatus_MPIE = mstatus[7];
    wire [1:0] mstatus_MPP  = mstatus[12:11];

    // mip reflects hardware interrupt lines (read-only)
    wire [31:0] mip_val = {20'd0, meip, 3'd0, mtip, 3'd0, msip, 3'd0};

    // Counters
    reg [63:0] cycle_cnt;
    reg [63:0] instret_cnt;

    // ------------------------------------------------------------------
    // CSR read port + validity
    // ------------------------------------------------------------------
    wire [11:0] csr_addr = instr[31:20];

    reg csr_valid;
    always @(*) begin
        case (csr_addr)
            12'h300, 12'h301, 12'h302, 12'h303, 12'h304, 12'h305, 12'h306,
            12'h340, 12'h341, 12'h342, 12'h343, 12'h344,
            12'hF11, 12'hF12, 12'hF13, 12'hF14,
            12'hC00, 12'hC01, 12'hC02:  csr_valid = 1'b1;
            default:                     csr_valid = 1'b0;
        endcase
    end

    reg [31:0] csr_rdata;
    always @(*) begin
        case (csr_addr)
            12'h300: csr_rdata = mstatus;
            12'h301: csr_rdata = `MISA_VALUE;
            12'h302: csr_rdata = medeleg;
            12'h303: csr_rdata = mideleg;
            12'h304: csr_rdata = mie;
            12'h305: csr_rdata = mtvec;
            12'h306: csr_rdata = mcounteren;
            12'h340: csr_rdata = mscratch;
            12'h341: csr_rdata = mepc;
            12'h342: csr_rdata = mcause;
            12'h343: csr_rdata = mtval;
            12'h344: csr_rdata = mip_val;
            12'hF11: csr_rdata = 32'd0;              // mvendorid
            12'hF12: csr_rdata = 32'd0;              // marchid
            12'hF13: csr_rdata = 32'd0;              // mimpid
            12'hF14: csr_rdata = 32'd0;              // mhartid
            12'hC00: csr_rdata = cycle_cnt[31:0];
            12'hC01: csr_rdata = mtime[31:0];
            12'hC02: csr_rdata = instret_cnt[31:0];
            default: csr_rdata = 32'd0;
        endcase
    end

    // CSR instruction type (f3) and whether it writes
    wire csr_is_write = (f3 == 3'b001)                          // CSRRW
                      || (f3 == 3'b010 && |rs1)                 // CSRRS rs1!=0
                      || (f3 == 3'b011 && |rs1)                 // CSRRC rs1!=0
                      || (f3 == 3'b101)                         // CSRRWI
                      || (f3 == 3'b110 && |instr[19:15])        // CSRRSI uimm!=0
                      || (f3 == 3'b111 && |instr[19:15]);       // CSRRCI uimm!=0

    wire [31:0] csr_wdata = (f3[2]) ? {27'd0, instr[19:15]} : rs1_val;  // imm vs rs1
    wire [31:0] csr_setmask = (f3 == 3'b010 || f3 == 3'b011 || f3 == 3'b110 || f3 == 3'b111)
                              ? ((f3[2]) ? {27'd0, instr[19:15]} : rs1_val) : 32'd0;
    // new value: CSRRW/CSRRWI -> wdata; CSRRS/RSI -> rdata|mask; CSRRC/RCI -> rdata&~mask
    reg [31:0] csr_new;
    always @(*) begin
        case (f3)
            3'b001, 3'b101: csr_new = csr_wdata;
            3'b010, 3'b110: csr_new = csr_rdata | csr_setmask;
            3'b011, 3'b111: csr_new = csr_rdata & ~csr_setmask;
            default:        csr_new = csr_rdata;
        endcase
    end

    wire csr_is_counter = (csr_addr == 12'hC00 || csr_addr == 12'hC01 || csr_addr == 12'hC02);
    // Illegal CSR access:
    //  - address not implemented, OR
    //  - U-mode touching anything other than a read-only counter
    wire csr_illegal = ~csr_valid ||
                       (priv_mode == PRIV_U && !(csr_is_counter && ~csr_is_write));

    // CSR write happens in the sequential block (see FSM).  Read-only CSRs
    // (misa, mip, ids, counters) ignore writes rather than trapping.
    wire csr_is_ro = (csr_addr == 12'h301 || csr_addr == 12'h344 ||
                      csr_addr == 12'hF11 || csr_addr == 12'hF12 ||
                      csr_addr == 12'hF13 || csr_addr == 12'hF14 ||
                      csr_is_counter);

    // ------------------------------------------------------------------
    // Interrupt / exception detection
    // ------------------------------------------------------------------
    wire [31:0] irq_masked = mip_val & mie & 32'h0000_0888;   // MSIP/MTIP/MEIP
    wire        irq_pend   = (irq_masked != 32'd0);
    // M-interrupts deliverable from U-mode always; from M-mode need mstatus.MIE
    wire        irq_taken  = irq_pend && (priv_mode == PRIV_U || mstatus_MIE);

    // Priority encoder for which IRQ to report (MEIP > MTIP > MSIP, arbitrary)
    wire [4:0] irq_cause = irq_masked[11] ? 5'd11 :
                           irq_masked[7]  ? 5'd7  : 5'd3;

    // Synchronous exception causes (computed combinationally during EXEC)
    wire exc_ecall_u   = (opcode == 7'b1110011) && (f3 == 3'b000) && (instr[31:20] == 12'h000) && (priv_mode == PRIV_U);
    wire exc_ecall_m   = (opcode == 7'b1110011) && (f3 == 3'b000) && (instr[31:20] == 12'h000) && (priv_mode == PRIV_M);
    wire exc_ebreak    = (opcode == 7'b1110011) && (f3 == 3'b000) && (instr[31:20] == 12'h001);
    wire exc_csr       = (opcode == 7'b1110011) && (f3 != 3'b000) && csr_illegal;

    // ------------------------------------------------------------------
    // Load / store / AMO datapath registers
    // ------------------------------------------------------------------
    reg [31:0] ld_A, ld_base;      // load address, word-aligned base
    reg [1:0]  ld_size;            // 0=byte 1=half 2=word
    reg        ld_unsigned;
    reg [31:0] ld_data1, ld_data2;

    reg [31:0] st_A, st_base;
    reg [1:0]  st_size;
    reg [3:0]  st_wstrb1, st_wstrb2;
    reg [31:0] st_wdata1, st_wdata2;
    reg        st_cross;

    reg [31:0] amo_addr, amo_rs2, amo_data;
    reg [4:0]  amo_funct5;
    reg        lr_valid;
    reg [31:0] lr_addr;
    reg        sc_ok_r;
    reg        ld_cross;

    // AMO store value (driven combinationally below, used by bus mux above)
    wire [31:0] amo_wdata_out;

    // ------------------------------------------------------------------
    // Bus control (combinational, driven by FSM state)
    // ------------------------------------------------------------------
    reg [3:0] state;
    localparam [3:0]
        S_RESET  = 4'd0,
        S_IFETCH = 4'd1,
        S_EXEC   = 4'd2,
        S_LDR1   = 4'd3,
        S_LDR2   = 4'd4,
        S_LDWB   = 4'd5,
        S_STR1   = 4'd6,
        S_STR2   = 4'd7,
        S_AMORD  = 4'd8,
        S_AMOWR  = 4'd9,
        S_AMOWB  = 4'd10;

    wire st_is_write = (state == S_STR1) || (state == S_STR2) || (state == S_AMOWR);

    assign mem_req   = (state == S_IFETCH) || (state == S_LDR1) || (state == S_LDR2) ||
                       st_is_write;
    assign mem_we    = st_is_write;
    assign mem_addr  = (state == S_IFETCH) ? pc :
                       (state == S_LDR1)   ? ld_base :
                       (state == S_LDR2)   ? (ld_base + 32'd4) :
                       (state == S_STR1)   ? st_base :
                       (state == S_STR2)   ? (st_base + 32'd4) :
                       amo_addr;
    assign mem_wstrb = (state == S_STR1) ? st_wstrb1 :
                       (state == S_STR2) ? st_wstrb2 : 4'b1111;
    assign mem_wdata = (state == S_AMOWR) ? amo_wdata_out :
                       (state == S_STR1) ? st_wdata1 :
                       (state == S_STR2) ? st_wdata2 : rs2_val;

    // Read byte-enable: which byte lanes of the read word the current load
    // actually consumes.  Needed for MMIO devices with read side effects
    // (e.g. the UART RBR pops on a byte-lane-0 read).
    reg [3:0] rbe_c;
    always @(*) begin
        case (state)
            S_IFETCH: rbe_c = 4'b1111;
            S_LDR1: begin
                if (ld_size == 2'd0)
                    rbe_c = 4'b0001 << ld_A[1:0];                       // byte
                else if (ld_size == 2'd1)
                    rbe_c = ld_cross ? (4'b0001 << ld_A[1:0])           // half, 2nd half
                                     : (4'b0011 << ld_A[1:0]);          // half
                else
                    rbe_c = ld_cross ? (4'b1111 & ~((4'b0001 << ld_A[1:0]) - 4'b0001))
                                     : 4'b1111;                         // word
            end
            S_LDR2: begin
                // 2nd beat: word-cross needs lanes 0..off-1, half-cross lane 0
                rbe_c = (ld_size == 2'd2) ? ((4'b0001 << ld_A[1:0]) - 4'b0001)
                                          : 4'b0001;
            end
            default: rbe_c = 4'b1111;
        endcase
    end
    assign mem_be = rbe_c;

    assign debug_finish = 1'b0;

    // ------------------------------------------------------------------
    // Instruction class decode (used during S_EXEC)
    // ------------------------------------------------------------------
    wire is_lui    = (opcode == 7'b0110111);
    wire is_auipc  = (opcode == 7'b0010111);
    wire is_jal    = (opcode == 7'b1101111);
    wire is_jalr   = (opcode == 7'b1100111);
    wire is_branch = (opcode == 7'b1100011);
    wire is_load   = (opcode == 7'b0000011);
    wire is_store  = (opcode == 7'b0100011);
    wire is_opimm  = (opcode == 7'b0010011);
    wire is_op     = (opcode == 7'b0110011);
    wire is_system = (opcode == 7'b1110011);
    wire is_fence  = (opcode == 7'b0001111);   // fence/fence.i/fence.tso -> NOP
    wire is_amo    = (opcode == 7'b0101111);

    wire [11:0] sys_imm = instr[31:20];
    wire is_ecall  = is_system && (f3 == 3'b000) && (sys_imm == 12'h000);
    wire is_ebreak = is_system && (f3 == 3'b000) && (sys_imm == 12'h001);
    wire is_mret   = is_system && (f3 == 3'b000) && (sys_imm == 12'h302);
    wire is_wfi    = is_system && (f3 == 3'b000) && (sys_imm == 12'h105);
    wire is_csr_op = is_system && (f3 != 3'b000) &&
                     (f3 == 3'b001 || f3 == 3'b010 || f3 == 3'b011 ||
                      f3 == 3'b101 || f3 == 3'b110 || f3 == 3'b111);

    // ------------------------------------------------------------------
    // Illegal-instruction detection
    // ------------------------------------------------------------------
    wire illegal_opcode = !(is_lui || is_auipc || is_jal || is_jalr || is_branch ||
                            is_load || is_store || is_opimm || is_op ||
                            is_system || is_fence || is_amo);
    wire illegal_branch = is_branch && (f3 == 3'b010 || f3 == 3'b011);
    wire illegal_jalr   = is_jalr && (f3 != 3'b000);
    wire illegal_load   = is_load && !(f3 == 3'b000 || f3 == 3'b001 || f3 == 3'b010 ||
                                       f3 == 3'b100 || f3 == 3'b101);
    wire illegal_store  = is_store && !(f3 == 3'b000 || f3 == 3'b001 || f3 == 3'b010);
    // OP (0110011) legal funct7 in RV32IMA:
    //   0000000 -> add/sll/slt/sltu/xor/srl/or/and   (RV32I base)
    //   0100000 -> sub (f3=000) / sra (f3=101)
    //   0000001 -> M-ext (mul*/div*/rem*)
    // Any other funct7 is illegal.
    wire illegal_op     = is_op && (f7 != 7'b0000000) &&
                          (f7 != 7'b0100000) && (f7 != 7'b0000001);
    wire illegal_opimm  = is_opimm &&
                          ((f3 == 3'b001 && instr[31:25] != 7'b0000000) ||   // slli
                           (f3 == 3'b101 && instr[31:25] != 7'b0000000 &&
                                          instr[31:25] != 7'b0100000));      // srli/srai
    wire illegal_amo    = is_amo && !((f3 == 3'b010) &&
                           (instr[31:27] == 5'b00000 || instr[31:27] == 5'b00001 ||
                            instr[31:27] == 5'b00010 || instr[31:27] == 5'b00011 ||
                            instr[31:27] == 5'b00100 || instr[31:27] == 5'b01000 ||
                            instr[31:27] == 5'b01100 || instr[31:27] == 5'b10000 ||
                            instr[31:27] == 5'b10100 || instr[31:27] == 5'b11000 ||
                            instr[31:27] == 5'b11100));
    wire illegal_system = is_system && !(
                            (f3 == 3'b000 && (sys_imm == 12'h000 || sys_imm == 12'h001 ||
                                              sys_imm == 12'h302 || sys_imm == 12'h105)) ||
                            (is_csr_op && !csr_illegal));
    wire illegal_mret_u = is_mret && (priv_mode != PRIV_M);

    wire exc_illegal = illegal_opcode || illegal_branch || illegal_jalr ||
                       illegal_load || illegal_store || illegal_op ||
                       illegal_opimm || illegal_amo || illegal_system ||
                       illegal_mret_u;

    wire exc_any = exc_illegal || exc_ecall_u || exc_ecall_m || exc_ebreak || exc_csr;

    // ------------------------------------------------------------------
    // Branch condition
    // ------------------------------------------------------------------
    wire branch_taken =
        (f3 == 3'b000 && rs1_val ==  rs2_val) ||
        (f3 == 3'b001 && rs1_val !=  rs2_val) ||
        (f3 == 3'b100 && $signed(rs1_val) <  $signed(rs2_val)) ||
        (f3 == 3'b101 && $signed(rs1_val) >= $signed(rs2_val)) ||
        (f3 == 3'b110 && rs1_val <  rs2_val) ||
        (f3 == 3'b111 && rs1_val >= rs2_val);

    // ------------------------------------------------------------------
    // Architectural next-PC for trap entry.  When an interrupt is taken at an
    // instruction boundary, mepc must point at the instruction that executes
    // next.  For jal/jalr/taken-branch that is the jump TARGET, not pc+4 --
    // using pc+4 there would silently DROP the jump (control-flow corruption:
    // the call/branch vanishes and execution resumes after it).  For every
    // other single-cycle instruction the next PC is simply pc+4.
    // ------------------------------------------------------------------
    wire [31:0] ctrl_next_pc =
        is_jal    ? (pc + imm_j) :
        is_jalr   ? ((rs1_val + imm_i) & 32'hFFFF_FFFE) :
        is_branch ? (branch_taken ? (pc + imm_b) : (pc + 32'd4)) :
                    (pc + 32'd4);

    // ------------------------------------------------------------------
    // AMO datapath (operates on the word-aligned address in amo_addr)
    // ------------------------------------------------------------------
    reg [31:0] amo_calc;
    always @(*) begin
        case (amo_funct5)
            5'b00000: amo_calc = amo_rs2 + amo_data;   // amoadd.w
            5'b00001: amo_calc = amo_rs2;              // amoswap.w
            5'b00100: amo_calc = amo_rs2 ^ amo_data;   // amoxor.w
            5'b01000: amo_calc = amo_rs2 | amo_data;   // amoor.w
            5'b01100: amo_calc = amo_rs2 & amo_data;   // amoand.w
            5'b10000: amo_calc = ($signed(amo_rs2) < $signed(amo_data)) ? amo_rs2 : amo_data;
            5'b10100: amo_calc = ($signed(amo_rs2) > $signed(amo_data)) ? amo_rs2 : amo_data;
            5'b11000: amo_calc = (amo_rs2 < amo_data) ? amo_rs2 : amo_data;
            5'b11100: amo_calc = (amo_rs2 > amo_data) ? amo_rs2 : amo_data;
            default:  amo_calc = amo_rs2;
        endcase
    end
    // sc.w stores rs2; every other storing AMO stores the computed value
    assign amo_wdata_out = (amo_funct5 == 5'b00011) ? amo_rs2 : amo_calc;

    // ------------------------------------------------------------------
    // Load control (computed in S_EXEC from instr/regs, latched into regs)
    // ------------------------------------------------------------------
    wire [1:0]  ld_size_c = (f3 == 3'b000 || f3 == 3'b100) ? 2'd0 :   // byte
                            (f3 == 3'b001 || f3 == 3'b101) ? 2'd1 :   // half
                                                             2'd2;    // word
    wire        ld_unsigned_c = (f3 == 3'b100 || f3 == 3'b101);
    wire [31:0] ld_A_c = rs1_val + imm_i;
    wire        ld_cross_c = (ld_size_c == 2'd2 && ld_A_c[1:0] != 2'd0) ||
                             (ld_size_c == 2'd1 && ld_A_c[1:0] == 2'd3);

    // Load result extraction: ld_comb is the (possibly 2-word) little-endian
    // window around the access; extract at byte offset ld_A[1:0].
    wire [63:0] ld_comb = {ld_data2, ld_data1};
    wire [5:0]  ld_off8 = {1'b0, ld_A[1:0], 3'b000};
    reg [31:0]  ld_result;
    always @(*) begin
        case (ld_size)
            2'd0:    ld_result = ld_unsigned
                                  ? {24'd0, ld_comb[ld_off8 +: 8]}      // lbu
                                  : {{24{ld_comb[ld_off8 + 7]}},
                                     ld_comb[ld_off8 +: 8]};            // lb (sext)
            2'd1:    ld_result = ld_unsigned
                                  ? {16'd0, ld_comb[ld_off8 +: 16]}     // lhu
                                  : {{16{ld_comb[ld_off8 + 15]}},
                                     ld_comb[ld_off8 +: 16]};           // lh (sext)
            2'd2:    ld_result = ld_comb[ld_off8 +: 32];                // lw
            default: ld_result = 32'd0;
        endcase
    end

    // ------------------------------------------------------------------
    // Store control (computed in S_EXEC, latched into regs)
    // ------------------------------------------------------------------
    wire [1:0]  st_size_c = (f3 == 3'b000) ? 2'd0 : (f3 == 3'b001) ? 2'd1 : 2'd2;
    wire [31:0] st_A_c    = rs1_val + imm_s;
    wire [1:0]  st_off_c  = st_A_c[1:0];
    wire [2:0]  st_fmo_c  = 3'd4 - {1'b0, st_off_c};   // bytes left in first word
    wire [2:0]  st_n1_c   = (st_size_c == 2'd0) ? 3'd1 :
                            (st_size_c == 2'd1) ? ((st_fmo_c >= 3'd2) ? 3'd2 : 3'd1) :
                                                  st_fmo_c;
    wire [2:0]  st_n2_c   = (st_size_c == 2'd0) ? 3'd0 :
                            (st_size_c == 2'd1) ? ((st_fmo_c == 3'd1) ? 3'd1 : 3'd0) :
                                                  {1'b0, st_off_c};
    wire        st_cross_c = (st_n2_c != 3'd0);

    reg [3:0] mask1_lut, mask2_lut;
    always @(*) begin
        case (st_n1_c)
            3'd0:    mask1_lut = 4'b0000;
            3'd1:    mask1_lut = 4'b0001;
            3'd2:    mask1_lut = 4'b0011;
            3'd3:    mask1_lut = 4'b0111;
            default: mask1_lut = 4'b1111;
        endcase
    end
    always @(*) begin
        case (st_n2_c)
            3'd0:    mask2_lut = 4'b0000;
            3'd1:    mask2_lut = 4'b0001;
            3'd2:    mask2_lut = 4'b0011;
            3'd3:    mask2_lut = 4'b0111;
            default: mask2_lut = 4'b1111;
        endcase
    end
    wire [3:0]  st_wstrb1_c = mask1_lut << st_off_c;
    wire [3:0]  st_wstrb2_c = mask2_lut;
    wire [31:0] st_wdata1_c = rs2_val << {st_off_c, 3'b000};
    wire [31:0] st_wdata2_c = rs2_val >> {1'b0, st_n1_c, 3'b000};

    // ------------------------------------------------------------------
    // Trap entry helper (called from the FSM clocked block)
    // ------------------------------------------------------------------
    task take_trap;
        input [31:0] cause;
        input [31:0] epc_val;
        input [31:0] val;
        begin
            mepc           <= epc_val;
            mcause         <= cause;
            mtval          <= val;
            mstatus[3]     <= 1'b0;            // MIE  <- 0
            mstatus[7]     <= mstatus_MIE;     // MPIE <- old MIE
            mstatus[12:11] <= priv_mode;       // MPP  <- previous privilege
            priv_mode      <= PRIV_M;
            pc             <= mtvec & 32'hFFFF_FFFC;   // direct-mode base
            state          <= S_IFETCH;
        end
    endtask

    // ------------------------------------------------------------------
    // Main sequential block: FSM + architectural state
    //
    // Bus protocol: reads are combinational in the SoC (mem_rvalid =
    // mem_req & ~mem_we, unmapped -> 0); writes are committed by the SoC
    // on the clock edge at which mem_req & mem_we are asserted.
    // ------------------------------------------------------------------
    always @(posedge clk) begin
        if (!rst_n) begin
            // Register file (x10/x11 = boot a0/a1 per RISC-V boot ABI)
            for (ri = 0; ri < 32; ri = ri + 1)
                x[ri] <= (ri == 10) ? boot_a0 :
                         (ri == 11) ? boot_a1 : 32'd0;
            pc          <= `BASE_RAM;
            state       <= S_RESET;
            instr       <= 32'd0;
            mstatus     <= 32'd0;
            mie         <= 32'd0;
            mtvec       <= 32'd0;
            mscratch    <= 32'd0;
            mepc        <= 32'd0;
            mcause      <= 32'd0;
            mtval       <= 32'd0;
            medeleg     <= 32'd0;
            mideleg     <= 32'd0;
            mcounteren  <= 32'd0;
            priv_mode   <= PRIV_M;
            cycle_cnt   <= 64'd0;
            instret_cnt <= 64'd0;
            ld_A        <= 32'd0;
            ld_base     <= 32'd0;
            ld_size     <= 2'd0;
            ld_unsigned <= 1'b0;
            ld_data1    <= 32'd0;
            ld_data2    <= 32'd0;
            ld_cross    <= 1'b0;
            st_A        <= 32'd0;
            st_base     <= 32'd0;
            st_size     <= 2'd0;
            st_wstrb1   <= 4'd0;
            st_wstrb2   <= 4'd0;
            st_wdata1   <= 32'd0;
            st_wdata2   <= 32'd0;
            st_cross    <= 1'b0;
            amo_addr    <= 32'd0;
            amo_rs2     <= 32'd0;
            amo_data    <= 32'd0;
            amo_funct5  <= 5'd0;
            lr_valid    <= 1'b0;
            lr_addr     <= 32'd0;
            sc_ok_r     <= 1'b0;
        end else begin
            cycle_cnt <= cycle_cnt + 64'd1;

            case (state)
            // ----------------------------------------------------------
            S_RESET: begin
                state <= S_IFETCH;
            end

            // ----------------------------------------------------------
            S_IFETCH: begin
                if (mem_rvalid) begin
                    instr <= mem_rdata;
                    state <= S_EXEC;
                end
            end

            // ----------------------------------------------------------
            S_EXEC: begin
                if (exc_any) begin
                    // Synchronous exception: no architectural effects.
                    if (exc_ecall_u)      take_trap(32'd8,  pc, 32'd0);
                    else if (exc_ecall_m) take_trap(32'd11, pc, 32'd0);
                    else if (exc_ebreak)  take_trap(32'd3,  pc, 32'd0);
                    else                  take_trap(32'd2,  pc, instr); // illegal
                end else begin
                    instret_cnt <= instret_cnt + 64'd1;

                    // ---- writeback for single-cycle instructions ----
                    if (is_lui || is_auipc || is_opimm || is_op) begin
                        if (rd != 5'd0)
                            x[rd] <= is_m_ext ? mld_res : alu_res;
                    end else if (is_jal || is_jalr) begin
                        if (rd != 5'd0)
                            x[rd] <= pc + 32'd4;
                    end else if (is_csr_op) begin
                        if (rd != 5'd0)
                            x[rd] <= csr_rdata;      // rd <- OLD csr value
                        if (csr_is_write && !csr_is_ro) begin
                            case (csr_addr)
                                12'h300: mstatus    <= csr_new;
                                12'h302: medeleg    <= csr_new;
                                12'h303: mideleg    <= csr_new;
                                12'h304: mie        <= csr_new;
                                12'h305: mtvec      <= csr_new;
                                12'h306: mcounteren <= csr_new;
                                12'h340: mscratch   <= csr_new;
                                12'h341: mepc       <= csr_new;
                                12'h342: mcause     <= csr_new;
                                12'h343: mtval      <= csr_new;
                                default: ;   // RO CSRs ignore writes
                            endcase
                        end
                    end

                    // ---- per-instruction control flow / next state ----
                    if (is_mret) begin
                        // mret retires fully; a pending IRQ is delivered at
                        // the NEXT instruction boundary (see override below).
                        priv_mode  <= mstatus_MPP;
                        mstatus[3] <= mstatus_MPIE;
                        mstatus[7] <= 1'b1;
                        pc         <= mepc;
                        state      <= S_IFETCH;
                    end else if (is_load) begin
                        ld_A        <= ld_A_c;
                        ld_base     <= ld_A_c & 32'hFFFF_FFFC;
                        ld_size     <= ld_size_c;
                        ld_unsigned <= ld_unsigned_c;
                        ld_cross    <= ld_cross_c;
                        state       <= S_LDR1;
                    end else if (is_store) begin
                        st_A      <= st_A_c;
                        st_base   <= st_A_c & 32'hFFFF_FFFC;
                        st_size   <= st_size_c;
                        st_wstrb1 <= st_wstrb1_c;
                        st_wstrb2 <= st_wstrb2_c;
                        st_wdata1 <= st_wdata1_c;
                        st_wdata2 <= st_wdata2_c;
                        st_cross  <= st_cross_c;
                        // Clear the LR reservation only when a store touches
                        // the reserved word.  (Single-hart core: the only agent
                        // that can modify reserved RAM is this hart, so a
                        // successful SC to an untouched word is still correct;
                        // stores to other addresses must NOT kill the
                        // reservation, e.g. a compiler stack spill between
                        // LR and SC.)  A store of (1<<st_size_c) bytes at
                        // st_A_c touches words [st_A_c&~3 .. last&~3].
                        if (lr_valid &&
                            ((st_A_c & 32'hFFFF_FFFC) == lr_addr ||
                             ((st_A_c + (32'd1 << st_size_c) - 32'd1) & 32'hFFFF_FFFC) == lr_addr))
                            lr_valid <= 1'b0;
                        state     <= S_STR1;
                    end else if (is_amo) begin
                        amo_addr   <= rs1_val & 32'hFFFF_FFFC;
                        amo_rs2    <= rs2_val;
                        amo_funct5 <= instr[31:27];
                        lr_valid   <= 1'b0;  // any AMO except LR clears reservation
                        if (instr[31:27] == 5'b00010) begin          // lr.w
                            lr_valid <= 1'b1;
                            lr_addr  <= rs1_val & 32'hFFFF_FFFC;
                        end else if (instr[31:27] == 5'b00011) begin // sc.w
                            sc_ok_r <= lr_valid &&
                                       (lr_addr == (rs1_val & 32'hFFFF_FFFC));
                        end
                        state <= S_AMORD;
                    end else if (is_jal) begin
                        pc    <= pc + imm_j;
                        state <= S_IFETCH;
                    end else if (is_jalr) begin
                        pc    <= (rs1_val + imm_i) & 32'hFFFF_FFFE;
                        state <= S_IFETCH;
                    end else if (is_branch) begin
                        pc    <= branch_taken ? (pc + imm_b) : (pc + 32'd4);
                        state <= S_IFETCH;
                    end else begin
                        // lui/auipc/opimm/op, fence, wfi, ecall-M... (no:
                        // ecall traps above); everything else is pc+4.
                        pc    <= pc + 32'd4;
                        state <= S_IFETCH;
                    end

                    // ---- interrupt override ----
                    // Taken only at instruction boundaries: after the current
                    // instruction has fully retired (its effects above are
                    // committed), never mid-transfer, and never simultaneously
                    // with mret (mret retires first; the IRQ is then delivered
                    // at the next boundary).  mepc = ctrl_next_pc so that a
                    // trap landing on a jal/jalr/taken-branch resumes at the
                    // jump target instead of dropping it.
                    if (irq_taken && !(is_load || is_store || is_amo) && !is_mret)
                        take_trap({27'd0, irq_cause} | 32'h8000_0000,
                                  ctrl_next_pc, 32'd0);
                end
            end

            // ----------------------------------------------------------
            S_LDR1: begin
                ld_data1 <= mem_rdata;
                state    <= ld_cross ? S_LDR2 : S_LDWB;
            end

            S_LDR2: begin
                ld_data2 <= mem_rdata;
                state    <= S_LDWB;
            end

            S_LDWB: begin
                if (rd != 5'd0)
                    x[rd] <= ld_result;
                instret_cnt <= instret_cnt + 64'd1;
                pc    <= pc + 32'd4;
                state <= S_IFETCH;
                if (irq_taken)
                    take_trap({27'd0, irq_cause} | 32'h8000_0000,
                              pc + 32'd4, 32'd0);
            end

            // ----------------------------------------------------------
            S_STR1: begin
                // SoC commits byte-lane write on this clock edge.
                if (st_cross) begin
                    state <= S_STR2;
                end else begin
                    instret_cnt <= instret_cnt + 64'd1;
                    pc    <= pc + 32'd4;
                    state <= S_IFETCH;
                    if (irq_taken)
                        take_trap({27'd0, irq_cause} | 32'h8000_0000,
                                  pc + 32'd4, 32'd0);
                end
            end

            S_STR2: begin
                // SoC commits second beat on this clock edge.
                instret_cnt <= instret_cnt + 64'd1;
                pc    <= pc + 32'd4;
                state <= S_IFETCH;
                if (irq_taken)
                    take_trap({27'd0, irq_cause} | 32'h8000_0000,
                              pc + 32'd4, 32'd0);
            end

            // ----------------------------------------------------------
            S_AMORD: begin
                amo_data <= mem_rdata;
                if (amo_funct5 == 5'b00010)            // lr.w: load only
                    state <= S_AMOWB;
                else if (amo_funct5 == 5'b00011 && !sc_ok_r)  // sc.w failed
                    state <= S_AMOWB;
                else
                    state <= S_AMOWR;
            end

            S_AMOWR: begin
                // SoC commits the AMO store on this clock edge.
                state <= S_AMOWB;
            end

            S_AMOWB: begin
                if (rd != 5'd0) begin
                    if (amo_funct5 == 5'b00011)
                        x[rd] <= sc_ok_r ? 32'd0 : 32'd1;   // sc: 0=ok, 1=fail
                    else
                        x[rd] <= amo_data;                  // old memory value
                end
                instret_cnt <= instret_cnt + 64'd1;
                pc    <= pc + 32'd4;
                state <= S_IFETCH;
                if (irq_taken)
                    take_trap({27'd0, irq_cause} | 32'h8000_0000,
                              pc + 32'd4, 32'd0);
            end

            default: state <= S_IFETCH;
            endcase
        end
    end

endmodule
