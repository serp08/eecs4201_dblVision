module m_extension_unit #(
    parameter int DWIDTH=32
)(
    input logic clk,
    input logic rst,
    input logic start_i,
    input logic [6:0] opcode_i,
    input logic [6:0] funct7_i,
    input logic [2:0] funct3_i,
    input logic [DWIDTH-1:0] rs1_i,
    input logic [DWIDTH-1:0] rs2_i,
    output logic busy_o,
    output logic done_o,
    output logic [DWIDTH-1:0] res_o
);

localparam int COUNT_W = $clog2(DWIDTH);
localparam logic [COUNT_W-1:0] LAST_ITERATION = COUNT_W'(DWIDTH - 1);

logic [2*DWIDTH-1:0] accumulator_q; //the sum of terms added currently in the multiplication process 
logic [2*DWIDTH-1:0] multiplicand_q; //the first input that is shifted to the position corresponding to the bit being processed in the second input
logic [DWIDTH-1:0] multiplier_q; //multiplier bits that have not yet processed
logic [2:0] funct3_q;
logic negate_product_q; // bit signal that indicates a negated product 
logic [COUNT_W-1:0] iteration_q; //multiplication step counter, counts from 0 to DWIDTH-1

logic signed_a, signed_b;
logic [DWIDTH-1:0] magnitude_a, magnitude_b;
logic [2*DWIDTH-1:0] accumulator_next, product_next;


//calculates the next value of the accumulator and product based on the current values of the multiplicand and multiplier
always_comb begin
    signed_a = (funct3_i == 3'b001) || (funct3_i == 3'b010); /* signals that check for signed inputs*/
    signed_b = (funct3_i == 3'b001);

    magnitude_a = rs1_i; /* assumes unsigned inputs */
    magnitude_b = rs2_i;

    if (signed_a && rs1_i[DWIDTH-1]) /* if first input is signed, convert to positive magnitude */
        magnitude_a = (~rs1_i) + {{(DWIDTH-1){1'b0}}, 1'b1};

    if (signed_b && rs2_i[DWIDTH-1]) /* if second input is signed, convert to positive magnitude */
        magnitude_b = (~rs2_i) + {{(DWIDTH-1){1'b0}}, 1'b1};

    accumulator_next = accumulator_q; /* default the current accumulator value */
    if (multiplier_q[0]) /* if the least significant bit of the multiplier is 1, add the multiplicand to the accumulator */
        accumulator_next = accumulator_q + multiplicand_q;

    product_next = accumulator_next; /* product is the current value of the accumulator, which is the sum of all terms added so far */
    if (negate_product_q) /* negates the product if the final answer should be negative */
        product_next = (~accumulator_next) + {{(2*DWIDTH-1){1'b0}}, 1'b1};
end

//updates the stored registers based on the current state of the multiplication process
always_ff @(posedge clk) begin
    if (rst) begin
        busy_o           <= 1'b0;
        done_o           <= 1'b0;
        res_o            <= '0;
        accumulator_q    <= '0;
        multiplicand_q   <= '0;
        multiplier_q     <= '0;
        funct3_q         <= '0;
        negate_product_q <= 1'b0;
        iteration_q      <= '0;
    end else begin
        done_o <= 1'b0;

        if (!busy_o) begin
            // funct3 000-011 are MUL, MULH, MULHSU, and MULHU.
            if (start_i && (opcode_i == `R_TYPE) && (funct7_i == `F7_M) && (funct3_i <= 3'b011)) begin
                busy_o           <= 1'b1;
                accumulator_q    <= '0;
                multiplicand_q   <= {{DWIDTH{1'b0}}, magnitude_a};
                multiplier_q     <= magnitude_b;
                funct3_q         <= funct3_i;
                negate_product_q <= ((signed_a && rs1_i[DWIDTH-1]) ^ (signed_b && rs2_i[DWIDTH-1]));
                iteration_q      <= '0;
            end
        end else begin
            accumulator_q  <= accumulator_next;
            multiplicand_q <= multiplicand_q << 1;
            multiplier_q   <= multiplier_q >> 1;

            if (iteration_q == LAST_ITERATION) begin
                busy_o <= 1'b0;
                done_o <= 1'b1;

                if (funct3_q == 3'b000)
                    res_o <= product_next[DWIDTH-1:0]; // MUL
                else
                    res_o <= product_next[2*DWIDTH-1:DWIDTH]; // High half
                end else begin
                    iteration_q <= iteration_q + 1'b1;
            end
        end
    end
end

endmodule : m_extension_unit