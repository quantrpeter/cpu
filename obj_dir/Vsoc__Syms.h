// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VSOC__SYMS_H_
#define VERILATED_VSOC__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vsoc.h"

// INCLUDE MODULE CLASSES
#include "Vsoc___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vsoc__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vsoc* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vsoc___024root                 TOP;

    // CONSTRUCTORS
    Vsoc__Syms(VerilatedContext* contextp, const char* namep, Vsoc* modelp);
    ~Vsoc__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
