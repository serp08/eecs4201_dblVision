`include "constants.svh"
module forwarding_unit #(
    parameter int DWIDTH = 32
)(
    // Inputs from Execute/Memory pipeline registers
    input logic [1:0] ex_mem_wbsel,
    input logic [DWIDTH-1:0] ex_mem_pc,       
    input logic [DWIDTH-1:0] m_data_o,      
    input logic [DWIDTH-1:0] ex_mem_res,      
    input logic ex_mem_regwren,
    input logic [4:0] ex_mem_rd,
    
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
    logic [DWIDTH-1:0] ex_mem_forward_value;

    assign ex_mem_forward_value = (ex_mem_wbsel == `WB_PC4) ? ex_mem_pc + DWIDTH'(4) : (ex_mem_wbsel == `WB_MEM) ? m_data_o : ex_mem_res;

    always_comb begin
        ex_rs1_fwd = id_ex_rs1data;
        if (ex_mem_regwren && (ex_mem_rd != 0) && (ex_mem_rd == id_ex_rs1)) begin
            ex_rs1_fwd = ex_mem_forward_value;
        end else if (m_wb_regwren && (m_wb_rd != 0) && (m_wb_rd == id_ex_rs1)) begin
            ex_rs1_fwd = wb_data;
        end

        ex_rs2_fwd = id_ex_rs2data;
        if ((id_ex_rs2sel || id_ex_memwren) && ex_mem_regwren && (ex_mem_rd != 0) && (ex_mem_rd == id_ex_rs2)) begin
            ex_rs2_fwd = ex_mem_forward_value;
        end else if ((id_ex_rs2sel || id_ex_memwren) && m_wb_regwren && (m_wb_rd != 0) && (m_wb_rd == id_ex_rs2)) begin
            ex_rs2_fwd = wb_data;
        end
    end

endmodule: forwarding_unit