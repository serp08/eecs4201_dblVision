// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtemplate_tb.h for the primary calling header

#include "Vtemplate_tb__pch.h"

void Vtemplate_tb___024root___ctor_var_reset(Vtemplate_tb___024root* vlSelf);

Vtemplate_tb___024root::Vtemplate_tb___024root(Vtemplate_tb__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtemplate_tb___024root___ctor_var_reset(this);
}

void Vtemplate_tb___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtemplate_tb___024root::~Vtemplate_tb___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
