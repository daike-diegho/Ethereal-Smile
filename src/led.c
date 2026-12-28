// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Driver dos LEDs.

#include "led.h"
#include "config.h"

#include "pico/stdlib.h"
#include "hardware/pwm.h"

static uint slice_num;

void led_init(void)
{
    gpio_set_function(
        LED_PWM_PIN,
        GPIO_FUNC_PWM);

    slice_num =
        pwm_gpio_to_slice_num(LED_PWM_PIN);

    pwm_set_wrap(
        slice_num,
        LED_PWM_WRAP);

    pwm_set_gpio_level(
        LED_PWM_PIN,
        0);

    pwm_set_enabled(
        slice_num,
        true);
}

void led_set_brightness(uint8_t brightness)
{
    pwm_set_gpio_level(
        LED_PWM_PIN,
        brightness);
}
