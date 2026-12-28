// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Interface publica dos LEDs

#ifndef LED_H
#define LED_H

#include <stdint.h>

void led_init(void);
void led_set_brightness(uint8_t brightness);

#endif
