// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vsoc.h for the primary calling header

#ifndef VERILATED_VSOC___024ROOT_H_
#define VERILATED_VSOC___024ROOT_H_  // guard

#include "verilated.h"


class Vsoc__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vsoc___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk,0,0);
        VL_IN8(rst_n,0,0);
        VL_IN8(dbg_we,0,0);
        VL_OUT8(sim_finish,0,0);
        VL_IN8(rx_stb_in,0,0);
        VL_IN8(rx_byte_in,7,0);
        VL_OUT8(rx_full,0,0);
        VL_OUT8(tx_stb_out,0,0);
        VL_OUT8(tx_byte_out,7,0);
        CData/*0:0*/ soc__DOT__mem_req;
        CData/*0:0*/ soc__DOT__mem_we;
        CData/*3:0*/ soc__DOT__mem_wstrb;
        CData/*0:0*/ soc__DOT__sim_finish_reg;
        CData/*0:0*/ soc__DOT__u_plic__DOT__mem_rvalid;
        CData/*4:0*/ soc__DOT__u_plic__DOT__claim_id;
        CData/*0:0*/ soc__DOT__u_plic__DOT__bus_wr;
        CData/*0:0*/ soc__DOT__u_plic__DOT__is_enable;
        CData/*0:0*/ soc__DOT__u_plic__DOT__is_thresh;
        CData/*0:0*/ soc__DOT__u_plic__DOT__is_claim;
        CData/*3:0*/ soc__DOT__u_uart__DOT__ier;
        CData/*7:0*/ soc__DOT__u_uart__DOT__lcr;
        CData/*7:0*/ soc__DOT__u_uart__DOT__mcr;
        CData/*7:0*/ soc__DOT__u_uart__DOT__scr;
        CData/*7:0*/ soc__DOT__u_uart__DOT__dll_lo;
        CData/*7:0*/ soc__DOT__u_uart__DOT__dll_hi;
        CData/*0:0*/ soc__DOT__u_uart__DOT__fifo_en;
        CData/*0:0*/ soc__DOT__u_uart__DOT__bus_wr;
        CData/*0:0*/ soc__DOT__u_uart__DOT__wr_r2;
        CData/*0:0*/ soc__DOT__u_uart__DOT__fcr_clr_rx;
        CData/*0:0*/ soc__DOT__u_uart__DOT__fcr_clr_tx;
        CData/*3:0*/ soc__DOT__u_uart__DOT__tx_head;
        CData/*3:0*/ soc__DOT__u_uart__DOT__tx_tail;
        CData/*4:0*/ soc__DOT__u_uart__DOT__tx_count;
        CData/*0:0*/ soc__DOT__u_uart__DOT__thr_push;
        CData/*3:0*/ soc__DOT__u_uart__DOT__rx_head;
        CData/*3:0*/ soc__DOT__u_uart__DOT__rx_tail;
        CData/*4:0*/ soc__DOT__u_uart__DOT__rx_count;
        CData/*0:0*/ soc__DOT__u_uart__DOT__rx_push_ext;
        CData/*0:0*/ soc__DOT__u_uart__DOT__rx_push_lp;
        CData/*0:0*/ soc__DOT__u_uart__DOT__rbr_pop;
        CData/*4:0*/ soc__DOT__u_cpu__DOT__rd;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_m_ext;
        CData/*1:0*/ soc__DOT__u_cpu__DOT__priv_mode;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__mstatus_MIE;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__mstatus_MPIE;
        CData/*1:0*/ soc__DOT__u_cpu__DOT__mstatus_MPP;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__csr_is_write;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__csr_is_ro;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__irq_taken;
        CData/*4:0*/ soc__DOT__u_cpu__DOT__irq_cause;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__exc_ecall_u;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__exc_ecall_m;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__exc_ebreak;
        CData/*1:0*/ soc__DOT__u_cpu__DOT__ld_size;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__ld_unsigned;
        CData/*3:0*/ soc__DOT__u_cpu__DOT__st_wstrb1;
        CData/*3:0*/ soc__DOT__u_cpu__DOT__st_wstrb2;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__st_cross;
        CData/*4:0*/ soc__DOT__u_cpu__DOT__amo_funct5;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__lr_valid;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__sc_ok_r;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__ld_cross;
        CData/*3:0*/ soc__DOT__u_cpu__DOT__state;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_lui;
    };
    struct {
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_auipc;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_jal;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_jalr;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_branch;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_load;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_store;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_opimm;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_op;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_amo;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_mret;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__is_csr_op;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__exc_any;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__branch_taken;
        CData/*1:0*/ soc__DOT__u_cpu__DOT__ld_size_c;
        CData/*0:0*/ soc__DOT__u_cpu__DOT__ld_unsigned_c;
        CData/*1:0*/ soc__DOT__u_cpu__DOT__st_size_c;
        CData/*2:0*/ soc__DOT__u_cpu__DOT__st_n1_c;
        CData/*2:0*/ soc__DOT__u_cpu__DOT__st_n2_c;
        CData/*3:0*/ soc__DOT__u_cpu__DOT__mask1_lut;
        CData/*3:0*/ soc__DOT__u_cpu__DOT__mask2_lut;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __VactContinue;
        SData/*15:0*/ soc__DOT__u_clint__DOT__tick_div;
        SData/*11:0*/ soc__DOT__u_cpu__DOT__csr_addr;
        VL_IN(boot_a0,31,0);
        VL_IN(boot_a1,31,0);
        VL_IN(dbg_addr,31,0);
        VL_IN(dbg_wdata,31,0);
        VL_OUT(dbg_rdata,31,0);
        IData/*31:0*/ soc__DOT__mem_addr;
        IData/*31:0*/ soc__DOT__mem_wdata;
        IData/*31:0*/ soc__DOT__mem_rdata;
        IData/*31:0*/ soc__DOT__u_clint__DOT__msip_reg;
        IData/*31:0*/ soc__DOT__u_plic__DOT__enable_reg;
        IData/*31:0*/ soc__DOT__u_plic__DOT__threshold_reg;
        IData/*31:0*/ soc__DOT__u_plic__DOT__in_service;
        IData/*31:0*/ soc__DOT__u_plic__DOT__fire;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__pc;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__instr;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__rs1_val;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__rs2_val;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__imm_i;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__imm_b;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__imm_j;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__alu_res;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mld_res;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mstatus;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mie;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mtvec;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mscratch;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mepc;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mcause;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mtval;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__medeleg;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mideleg;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__mcounteren;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__csr_rdata;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__csr_new;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__ld_A;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__ld_base;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__ld_data1;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__ld_data2;
    };
    struct {
        IData/*31:0*/ soc__DOT__u_cpu__DOT__st_base;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__st_wdata1;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__st_wdata2;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__amo_addr;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__amo_rs2;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__amo_data;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__lr_addr;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__ctrl_next_pc;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__ld_result;
        IData/*31:0*/ soc__DOT__u_cpu__DOT__st_A_c;
        IData/*31:0*/ soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0;
        IData/*31:0*/ __VactIterCount;
        QData/*63:0*/ soc__DOT__u_clint__DOT__mtimecmp;
        QData/*63:0*/ soc__DOT__u_clint__DOT__mtime_cnt;
        QData/*63:0*/ soc__DOT__u_cpu__DOT__cycle_cnt;
        QData/*63:0*/ soc__DOT__u_cpu__DOT__instret_cnt;
        VlUnpacked<IData/*31:0*/, 8388608> soc__DOT__ram;
        VlUnpacked<IData/*31:0*/, 32> soc__DOT__u_plic__DOT__priority_reg;
        VlUnpacked<CData/*7:0*/, 16> soc__DOT__u_uart__DOT__txf;
        VlUnpacked<CData/*7:0*/, 16> soc__DOT__u_uart__DOT__rxf;
        VlUnpacked<IData/*31:0*/, 32> soc__DOT__u_cpu__DOT__x;
    };
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vsoc__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vsoc___024root(Vsoc__Syms* symsp, const char* v__name);
    ~Vsoc___024root();
    VL_UNCOPYABLE(Vsoc___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
