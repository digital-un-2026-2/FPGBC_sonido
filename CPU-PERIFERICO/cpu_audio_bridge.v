module cpu_audio_bridge #(
    parameter AMP_ACTIVE_HIGH = 1'b1
)(
    input  wire        clk,
    input  wire        rst,
    // Interfaz desde CPU / bus / registros
    input  wire        wr_en,
    input  wire [1:0]  addr,        // 2'd0: ctrl, 2'd1: half_period, 2'd2: duty
    input  wire [31:0] wdata,
    output wire [31:0] rdata,
    // Salidas físicas hacia etapa de audio / TC8002D
    output wire        audio_l,
    output wire        audio_r,
    output wire        amp_sd
);

    reg        reg_enable;
    reg        reg_tone_en;
    reg        reg_amp_en;
    reg [23:0] reg_half_period;
    reg [7:0]  reg_duty;

    reg [23:0] tone_cnt;
    reg        tone_wave;
    reg [7:0]  pwm_cnt;

    // Escritura de registros desde la CPU / bus
    always @(posedge clk) begin
        if (rst) begin
            reg_enable      <= 1'b0;
            reg_tone_en     <= 1'b0;
            reg_amp_en      <= 1'b0;
            reg_half_period <= 24'd0;
            reg_duty        <= 8'd0;
        end else if (wr_en) begin
            case (addr)
                2'd0: begin
                    reg_enable  <= wdata[0];
                    reg_tone_en <= wdata[1];
                    reg_amp_en  <= wdata[2];
                end
                2'd1: begin
                    reg_half_period <= wdata[23:0];
                end
                2'd2: begin
                    reg_duty <= wdata[7:0];
                end
                default: ;
            endcase
        end
    end

    // Lectura sencilla de estado / registros
    assign rdata = (addr == 2'd0) ? {29'd0, reg_amp_en, reg_tone_en, reg_enable} :
                   (addr == 2'd1) ? {8'd0, reg_half_period} :
                   (addr == 2'd2) ? {24'd0, reg_duty} :
                                    32'd0;

    // Generación de tono y portadora PWM
    always @(posedge clk) begin
        if (rst || !reg_enable) begin
            tone_cnt  <= 24'd0;
            tone_wave <= 1'b0;
            pwm_cnt   <= 8'd0;
        end else begin
            pwm_cnt <= pwm_cnt + 8'd1;

            if (!reg_tone_en || (reg_half_period == 24'd0)) begin
                tone_cnt  <= 24'd0;
                tone_wave <= 1'b0;
            end else if (tone_cnt >= (reg_half_period - 24'd1)) begin
                tone_cnt  <= 24'd0;
                tone_wave <= ~tone_wave;
            end else begin
                tone_cnt <= tone_cnt + 24'd1;
            end
        end
    end

    wire pwm_out = reg_enable && reg_tone_en && tone_wave && (pwm_cnt < reg_duty);

    assign audio_l = pwm_out;
    assign audio_r = pwm_out;
    assign amp_sd  = reg_enable ? (AMP_ACTIVE_HIGH ? reg_amp_en : ~reg_amp_en)
                                : (AMP_ACTIVE_HIGH ? 1'b0       : 1'b1);

endmodule
