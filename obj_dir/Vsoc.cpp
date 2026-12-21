// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vsoc__pch.h"

//============================================================
// Constructors

Vsoc::Vsoc(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vsoc__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , rst_n{vlSymsp->TOP.rst_n}
    , dbg_we{vlSymsp->TOP.dbg_we}
    , sim_finish{vlSymsp->TOP.sim_finish}
    , rx_stb_in{vlSymsp->TOP.rx_stb_in}
    , rx_byte_in{vlSymsp->TOP.rx_byte_in}
    , rx_full{vlSymsp->TOP.rx_full}
    , tx_stb_out{vlSymsp->TOP.tx_stb_out}
    , tx_byte_out{vlSymsp->TOP.tx_byte_out}
    , boot_a0{vlSymsp->TOP.boot_a0}
    , boot_a1{vlSymsp->TOP.boot_a1}
    , dbg_addr{vlSymsp->TOP.dbg_addr}
    , dbg_wdata{vlSymsp->TOP.dbg_wdata}
    , dbg_rdata{vlSymsp->TOP.dbg_rdata}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vsoc::Vsoc(const char* _vcname__)
    : Vsoc(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vsoc::~Vsoc() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vsoc___024root___eval_debug_assertions(Vsoc___024root* vlSelf);
#endif  // VL_DEBUG
void Vsoc___024root___eval_static(Vsoc___024root* vlSelf);
void Vsoc___024root___eval_initial(Vsoc___024root* vlSelf);
void Vsoc___024root___eval_settle(Vsoc___024root* vlSelf);
void Vsoc___024root___eval(Vsoc___024root* vlSelf);

void Vsoc::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vsoc::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vsoc___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vsoc___024root___eval_static(&(vlSymsp->TOP));
        Vsoc___024root___eval_initial(&(vlSymsp->TOP));
        Vsoc___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vsoc___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vsoc::eventsPending() { return false; }

uint64_t Vsoc::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vsoc::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vsoc___024root___eval_final(Vsoc___024root* vlSelf);

VL_ATTR_COLD void Vsoc::final() {
    Vsoc___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vsoc::hierName() const { return vlSymsp->name(); }
const char* Vsoc::modelName() const { return "Vsoc"; }
unsigned Vsoc::threads() const { return 1; }
void Vsoc::prepareClone() const { contextp()->prepareClone(); }
void Vsoc::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vsoc::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vsoc::trace()' called on model that was Verilated without --trace option");
}
