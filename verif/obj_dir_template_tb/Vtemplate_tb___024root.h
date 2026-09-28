// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtemplate_tb.h for the primary calling header

#ifndef VERILATED_VTEMPLATE_TB___024ROOT_H_
#define VERILATED_VTEMPLATE_TB___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtemplate_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtemplate_tb___024root final {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ template_tb__DOT__clk;
    CData/*0:0*/ template_tb__DOT__rst;
    CData/*3:0*/ template_tb__DOT__alusel;
    CData/*2:0*/ template_tb__DOT__hut__DOT__funct3_i;
    CData/*6:0*/ template_tb__DOT__hut__DOT__funct7_i;
    CData/*0:0*/ __Vtrigprevexpr___TOP__template_tb__DOT__clk__0;
    CData/*0:0*/ __VactPhaseResult;
    CData/*0:0*/ __VinactPhaseResult;
    CData/*0:0*/ __VnbaPhaseResult;
    IData/*31:0*/ template_tb__DOT____VlemExpr_0;
    IData/*31:0*/ template_tb__DOT__rs1;
    IData/*31:0*/ template_tb__DOT__rs2;
    IData/*31:0*/ template_tb__DOT__test_counter;
    IData/*31:0*/ template_tb__DOT__counter;
    IData/*31:0*/ template_tb__DOT__hut__DOT__pc_i;
    IData/*31:0*/ template_tb__DOT__hut__DOT__imm_i;
    IData/*31:0*/ __VactIterCount;
    IData/*31:0*/ __VinactIterCount;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 2> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;

    // INTERNAL VARIABLES
    Vtemplate_tb__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtemplate_tb___024root(Vtemplate_tb__Syms* symsp, const char* namep);
    ~Vtemplate_tb___024root();
    VL_UNCOPYABLE(Vtemplate_tb___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
