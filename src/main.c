// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\

#include "pico/stdlib.h"

#include "sensor.h"
#include "led.h"
#include "audio.h"
#include "utils.h"

#include <stdio.h>

int main(void)
{
    stdio_init_all();

    sleep_ms(2000);

    printf("===== ETHEREAL SMILE =====\n");

    // --------------------
    // Output modules
    // --------------------

    led_init();
    audio_init();

    led_set_brightness(0);
    audio_stop();

    // --------------------
    // Sensor
    // --------------------

    printf("Inicializando VL53L0X...\n");

    if (!sensor_init())
    {
        printf("ERRO: sensor_init() falhou\n");

        led_set_brightness(0);
        audio_stop();

        while (true)
        {
            sleep_ms(1000);
        }
    }

    printf("VL53L0X OK\n");
    printf("Sistema iniciado\n");

    // --------------------
    // Main loop
    // --------------------

    while (true)
    {
        uint16_t distance_mm =
            sensor_read_mm();

        uint8_t brightness =
            utils_distance_to_brightness(
                distance_mm);

        uint32_t frequency_hz =
            utils_distance_to_frequency(
                distance_mm);

        led_set_brightness(
            brightness);

        if (frequency_hz == 0)
        {
            audio_stop();
        }
        else
        {
            audio_set_frequency(
                frequency_hz);
        }

        printf(
            "distance=%u mm | brightness=%u | frequency=%lu Hz\n",
            distance_mm,
            brightness,
            (unsigned long)frequency_hz);

        sleep_ms(50);
    }
}
