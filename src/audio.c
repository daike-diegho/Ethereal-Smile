// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Driver de áudio.
//
// Gera o sinal PWM enviado pelo GP2
// para a entrada do PAM8403.

#include "audio.h"
#include "config.h"

#include "hardware/pwm.h"
#include "pico/stdlib.h"

#define SYSTEM_CLOCK_HZ 125000000u

static uint slice_num;

void audio_init(void)
{
    gpio_set_function(
        SPEAKER_PWM_PIN,
        GPIO_FUNC_PWM);

    slice_num =
        pwm_gpio_to_slice_num(SPEAKER_PWM_PIN);

    pwm_set_enabled(
        slice_num,
        false);

    pwm_set_gpio_level(
        SPEAKER_PWM_PIN,
        0);

    pwm_set_enabled(
        slice_num,
        true);
}

void audio_set_frequency(uint32_t frequency_hz)
{
    if (frequency_hz == 0)
    {
        audio_stop();
        return;
    }

    const float divider = 125.0f;

    uint32_t wrap =
        (uint32_t)(
            ((float)SYSTEM_CLOCK_HZ /
             (divider * (float)frequency_hz))
            - 1.0f);

    if (wrap > 65535u)
        wrap = 65535u;

    if (wrap < 1u)
        wrap = 1u;

    pwm_set_clkdiv(
        slice_num,
        divider);

    pwm_set_wrap(
        slice_num,
        (uint16_t)wrap);

    // 50% duty cycle
    pwm_set_gpio_level(
        SPEAKER_PWM_PIN,
        wrap / 2u);
}

void audio_stop(void)
{
    pwm_set_gpio_level(
        SPEAKER_PWM_PIN,
        0);
}
