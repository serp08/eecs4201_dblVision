
//load-use detection, stalling logic
    /*
      This logic utilizes signals that check for the usage of rs1 and rs2 in the decode stage,
      and checks if the instruction in the execute stage is a load instruction. If the instruction in the execute stage is a load instruction,
      and the instruction in the decode stage uses either rs1 or rs2, then a stall is generated to prevent a hazard.
    */
`include "constants.svh"
module load_use_detection_unit (
    input logic [6:0] d_opcode,
    input logic [4:0] id_ex_rd,
    input logic [4:0] d_rs1,
    input logic [4:0] d_rs2,
    input logic id_ex_memren,
    output logic load_use_stall
);
    logic d_uses_rs1, d_uses_rs2;
    always_comb begin 
        d_uses_rs1 = 1'b0;
        d_uses_rs2 = 1'b0;
        case (d_opcode)
            `R_TYPE: begin
                d_uses_rs1 = 1'b1;
                d_uses_rs2 = 1'b1;
            end
            `I_TYPE, `I_TYPE_L, `I_TYPE_JALR: d_uses_rs1 = 1'b1;
            `S_TYPE, `B_TYPE: begin
                d_uses_rs1 = 1'b1;
                d_uses_rs2 = 1'b1;
            end
            default: begin
                d_uses_rs1 = 1'b0;
                d_uses_rs2 = 1'b0;
            end
      endcase
    end

    assign load_use_stall = id_ex_memren && (id_ex_rd != 5'd0) && ((d_uses_rs1 && (id_ex_rd == d_rs1)) || (d_uses_rs2 && (id_ex_rd == d_rs2)));

endmodule: load_use_detection_unit 