module audio_top (
    input  wire        clk,
    input  wire        rst,
    // Interfaz de control desde CSR / bus
    input  wire        enable,
    input  wire        tone_en,
    input  wire        amp_sd_ctrl,
    input  wire [23:0] half_period,
    input  wire [7:0]  duty,
    // Salidas físicas hacia FPGA / etapa analógica
    output wire        audio_l,
    output wire        audio_r,
    output wire        amp_sd
);

    reg [23:0] tone_cnt;
    reg        tone_wave;
    reg [7:0]  pwm_cnt;

    // Generador de onda de tono y portadora PWM de 8 bits
    always @(posedge clk) begin
        if (rst || !enable) begin
            tone_cnt  <= 24'd0;
            tone_wave <= 1'b0;
            pwm_cnt   <= 8'd0;
        end else begin
            pwm_cnt <= pwm_cnt + 8'd1;

            if (!tone_en || (half_period == 24'd0)) begin
                tone_cnt  <= 24'd0;
                tone_wave <= 1'b0;
            end else if (tone_cnt >= (half_period - 24'd1)) begin
                tone_cnt  <= 24'd0;
                tone_wave <= ~tone_wave;
            end else begin
                tone_cnt <= tone_cnt + 24'd1;
            end
        end
    end

    wire audio_pwm = enable && tone_en && tone_wave && (pwm_cnt < duty);

    assign audio_l = audio_pwm;
    assign audio_r = audio_pwm;
    assign amp_sd  = enable ? amp_sd_ctrl : 1'b0;

endmodule
