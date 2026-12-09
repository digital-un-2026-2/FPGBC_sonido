#include "audio.h"
#include <generated/csr.h>

static uint32_t g_sys_clk_hz   = 40000000u;
static bool     g_amp_enabled  = false;
static bool     g_tone_enabled = false;

static void audio_write_ctrl(bool enable)
{
    uint32_t reg = 0;
    if (enable)         reg |= (1u << CSR_AUDIO_CTRL_ENABLE_OFFSET);
    if (g_tone_enabled) reg |= (1u << CSR_AUDIO_CTRL_TONE_EN_OFFSET);
    if (g_amp_enabled)  reg |= (1u << CSR_AUDIO_CTRL_AMP_SD_OFFSET);
    audio_ctrl_write(reg);
}

void audio_init(uint32_t sys_clk_hz)
{
    if (sys_clk_hz > 0u) {
        g_sys_clk_hz = sys_clk_hz;
    }
    g_amp_enabled  = true;
    g_tone_enabled = false;
    audio_tone_write(0u);
    audio_write_ctrl(true);
}

void audio_set_amp(bool enabled)
{
    g_amp_enabled = enabled;
    audio_write_ctrl(true);
}

void audio_play_freq(uint32_t freq_hz, uint8_t duty)
{
    if (freq_hz == 0u || duty == 0u) {
        audio_stop();
        return;
    }

    uint32_t half_period = g_sys_clk_hz / (2u * freq_hz);
    if (half_period > 0x00FFFFFFu) {
        half_period = 0x00FFFFFFu;
    }

    uint32_t tone_val =
        ((half_period & 0x00FFFFFFu) << CSR_AUDIO_TONE_HALF_PERIOD_OFFSET) |
        (((uint32_t)duty & 0xFFu)    << CSR_AUDIO_TONE_DUTY_OFFSET);

    audio_tone_write(tone_val);
    g_tone_enabled = true;
    audio_write_ctrl(true);
}

void audio_stop(void)
{
    g_tone_enabled = false;
    audio_write_ctrl(true);
}

bool audio_is_active(void)
{
    return (audio_status_read() & (1u << CSR_AUDIO_STATUS_ACTIVE_OFFSET)) != 0u;
}
