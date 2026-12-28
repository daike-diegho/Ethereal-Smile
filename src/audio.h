// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Interface pública do áudio.

#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>

void audio_init(void);
void audio_set_frequency(uint32_t frequency_hz);
void audio_stop(void);

#endif
