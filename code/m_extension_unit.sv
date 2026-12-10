`include "constants.svh"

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

localparam logic [6:0] OPCODE_OP = `R_TYPE; // R-type opcode used for M-extension as well
localparam logic [6:0] FUNCT7_M  = `F7_M; // funct7 for M-extension

// Shared registers
logic [2:0] funct3_q;
logic [COUNT_W-1:0] iteration_q; // step counter, counts from 0 to DWIDTH-1


//  MUL registers
logic [2*DWIDTH-1:0] accumulator_q; //the sum of terms added currently in the multiplication process 
logic [2*DWIDTH-1:0] multiplicand_q; //the first input that is shifted to the position corresponding to the bit being processed in the second input
logic [DWIDTH-1:0] multiplier_q; //multiplier bits that have not yet processed
logic negate_product_q; // bit signal that indicates a negated product 

// DIV registers
logic [DWIDTH-1:0] remainder_q; // partial remainder
logic [DWIDTH-1:0] quotient_q; // quotient bits shift in at the LSB
logic [DWIDTH-1:0] divisor_q; // divisor
logic negate_quotient_q;
logic negate_remainder_q;


// decode logic operands
// a failsafe for decode logic, ensuring instructions are M-instructions
logic m_op_valid;
assign m_op_valid = (opcode_i == OPCODE_OP) && (funct7_i == FUNCT7_M);

// MUL operands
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

// div operand prep
logic div_signed, dividend_neg, divisor_neg; // indicators for signed operations
logic [DWIDTH-1:0] abs_dividend, abs_divisor; // two's complement of signed operands

logic div_ge; // subtraction logic result, true if succeeds (divisor fits in next dividend section)
logic [DWIDTH:0] div_shifted, div_diff; // brings in the next dividend bit, diff is the result after subtraction

/* remainder: 
 *  next = div_diff where the subtraction follows through
 *  final: sign correction when the operation is complete
 * quotient:
 *  next: the shifted quotient
 *  final: sign correction
 */
logic [DWIDTH-1:0] remainder_next, quotient_next, quotient_final, remainder_final;
 

 /*
  * Special cases:
  * - Divide by zero: divisor is 0, so: div_ge is always true and
  *   negate_quotient always returns 0. Result: a register of all
  *   1s (-1)
  * - Sign overflow: due to absolute value division, division of
  *   the 0x80000000 by 1 is itself, returning the dividend as the
  *   quotient, as per specification needs
  */
always_comb begin
    div_signed = !funct3_i[0]; // funct3[0] = 0 > signed operation
    dividend_neg = div_signed && rs1_i[DWIDTH-1];
    divisor_neg = div_signed && rs2_i[DWIDTH-1];

    abs_dividend = dividend_neg ? ((~rs1_i) + {{(DWIDTH-1){1'b0}}, 1'b1}) : rs1_i;
    abs_divisor = divisor_neg ? ((~rs2_i) + {{(DWIDTH-1){1'b0}}, 1'b1}) : rs2_i;

    div_shifted = {remainder_q, quotient_q[DWIDTH-1]}; // shift next dividend bit
    div_ge = (div_shifted >= {1'b0, divisor_q}); // whether or not the divisor fits
    div_diff = div_shifted - {1'b0, divisor_q};

    // build the remainder and quotient based on div_ge
    remainder_next = div_ge ? div_diff[DWIDTH-1:0] : div_shifted[DWIDTH-1:0];
    quotient_next = {quotient_q[DWIDTH-2:0], div_ge};

    quotient_final = negate_quotient_q ? ((~quotient_next) + {{(DWIDTH-1){1'b0}}, 1'b1}) : quotient_next;
    remainder_final = negate_remainder_q ? ((~remainder_next) + {{(DWIDTH-1){1'b0}}, 1'b1}) : remainder_next;
end

//updates the stored registers based on the current state of the process
always_ff @(posedge clk) begin
    if (rst) begin // Initial state
        busy_o           <= 1'b0;
        done_o           <= 1'b0;
        res_o            <= '0;
        accumulator_q    <= '0;
        multiplicand_q   <= '0;
        multiplier_q     <= '0;
        funct3_q         <= '0;
        negate_product_q <= 1'b0;
        iteration_q      <= '0;
        // div
        remainder_q        <= '0;
        quotient_q         <= '0;
        divisor_q          <= '0;
        negate_quotient_q  <= 1'b0;
        negate_remainder_q <= 1'b0;
    end else begin
        done_o <= 1'b0;

         if (!busy_o) begin // Start cycle 
            if ((start_i && m_op_valid && funct3_i[2]) || (start_i && m_op_valid && !funct3_i[2])) begin
                busy_o <= 1'b1;
                funct3_q <= funct3_i;
                iteration_q <= '0;

                if (funct3_i[2]) begin
                    // DIV, DIVU, REM, REMU
                    remainder_q        <= '0; // starts blank
                    quotient_q         <= abs_dividend; // load dividend to be subtracted
                    divisor_q          <= abs_divisor; // a constant throughout the program
                    negate_quotient_q  <= (dividend_neg ^ divisor_neg) 
                                            && (rs2_i != '0); // signing + checks for divide by zero
                    negate_remainder_q <= dividend_neg;
                end else begin
                    // funct3 000-011 are MUL, MULH, MULHSU, and MULHU.
                    accumulator_q    <= '0;
                    multiplicand_q   <= {{DWIDTH{1'b0}}, magnitude_a};
                    multiplier_q     <= magnitude_b;
                    negate_product_q <=
                        ((signed_a && rs1_i[DWIDTH-1]) ^
                        (signed_b && rs2_i[DWIDTH-1]));
                end
            end
        end else begin // Iterate through remaining 31 bits
            if (funct3_q[2]) begin
                remainder_q <= remainder_next;
                quotient_q  <= quotient_next;
            end else begin
                accumulator_q  <= accumulator_next;
                multiplicand_q <= multiplicand_q << 1;
                multiplier_q   <= multiplier_q >> 1;
            end

            if (iteration_q == LAST_ITERATION) begin
                busy_o <= 1'b0;
                done_o <= 1'b1;

                if (funct3_q[2]) begin
                    if (funct3_q[1])
                        res_o <= remainder_final;  // REM, REMU
                    else
                        res_o <= quotient_final;   // DIV, DIVU
                end else begin
                    if (funct3_q == 3'b000)
                        res_o <= product_next[DWIDTH-1:0]; // MUL
                    else
                        res_o <= product_next[2*DWIDTH-1:DWIDTH]; // High half
                end 
            end else begin
                    iteration_q <= iteration_q + 1'b1;
            end
        end
    end
end

endmodule : m_extension_unit