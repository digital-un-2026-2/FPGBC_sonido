#ifndef FPGBC_AUDIO_H
#define FPGBC_AUDIO_H

#include <stdbool.h>
#include <stdint.h>

void audio_init(uint32_t sys_clk_hz);
void audio_set_amp(bool enabled);
void audio_play_freq(uint32_t freq_hz, uint8_t duty);
void audio_stop(void);
bool audio_is_active(void);

#endif /* FPGBC_AUDIO_H */
