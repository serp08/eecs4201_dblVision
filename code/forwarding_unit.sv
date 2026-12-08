`include "constants.svh"
module forwarding_unit #(
    parameter int DWIDTH = 32
)(
    // Inputs from Execute/Writeback pipeline registers
    input logic [1:0] e_wb_wbsel,
    input logic [DWIDTH-1:0] e_wb_pc,       
    input logic [DWIDTH-1:0] m_data_o,      
    input logic [DWIDTH-1:0] e_wb_res,      
    input logic e_wb_regwren,
    input logic [4:0] e_wb_rd,
    
    // Inputs from Memory/Writeback pipeline registers
    input logic m_wb_regwren,
    input logic [4:0] m_wb_rd,
    input logic [DWIDTH-1:0]  wb_data,

    // Inputs from the current instruction (ID/EX)
    input logic [4:0] id_ex_rs1,
    input logic [4:0] id_ex_rs2,
    input logic [DWIDTH-1:0] id_ex_rs1data,
    input logic [DWIDTH-1:0] id_ex_rs2data,
    input logic id_ex_rs2sel,
    input logic id_ex_memwren,

    // Outputs containing the forwarded data
    output logic [DWIDTH-1:0] ex_rs1_fwd,
    output logic [DWIDTH-1:0] ex_rs2_fwd 
);
    logic [DWIDTH-1:0] e_wb_forward_value;

    assign e_wb_forward_value = (e_wb_wbsel == `WB_PC4) ? e_wb_pc + DWIDTH'(4) : (e_wb_wbsel == `WB_MEM) ? m_data_o : e_wb_res;

    always_comb begin
        ex_rs1_fwd = id_ex_rs1data;
        if (e_wb_regwren && (e_wb_rd != 0) && (e_wb_rd == id_ex_rs1)) begin
            ex_rs1_fwd = e_wb_forward_value;
        end else if (m_wb_regwren && (m_wb_rd != 0) && (m_wb_rd == id_ex_rs1)) begin
            ex_rs1_fwd = wb_data;
        end

        ex_rs2_fwd = id_ex_rs2data;
        if ((id_ex_rs2sel || id_ex_memwren) && e_wb_regwren && (e_wb_rd != 0) && (e_wb_rd == id_ex_rs2)) begin
            ex_rs2_fwd = e_wb_forward_value;
        end else if ((id_ex_rs2sel || id_ex_memwren) && m_wb_regwren && (m_wb_rd != 0) && (m_wb_rd == id_ex_rs2)) begin
            ex_rs2_fwd = wb_data;
        end
    end

endmodule: forwarding_unit