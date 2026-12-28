// added to remember myself of the future stuff (a.k.a. the Nexus Plexus advancment, to be added in the Ethereal Smile Version 2)
// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Mapeamento da distância para os parâmetros
// de interação do Ethereal Smile.

#include "utils.h"
#include "config.h"

bool utils_distance_active(uint16_t distance_mm)
{
    // sensor_read_mm() retorna 0 em caso de erro.
    if (distance_mm == 0)
        return false;

    // A partir de 246 mm, o dispositivo fica inativo.
    if (distance_mm >= DISTANCE_OFF_MM)
        return false;

    return true;
}

uint8_t utils_distance_to_brightness(
    uint16_t distance_mm)
{
    if (!utils_distance_active(distance_mm))
        return 0;

    // Antes do início da faixa útil:
    // LEDs apagados.
    if (distance_mm <= DISTANCE_MIN_MM)
        return 0;

    // Entre 240 e 245 mm:
    // mantém brilho máximo.
    if (distance_mm >= DISTANCE_MAX_MM)
        return LED_PWM_WRAP;

    uint32_t numerator =
        (uint32_t)(distance_mm - DISTANCE_MIN_MM)
        * LED_PWM_WRAP;

    uint32_t denominator =
        DISTANCE_MAX_MM - DISTANCE_MIN_MM;

    return (uint8_t)(
        numerator / denominator);
}

uint32_t utils_distance_to_frequency(
    uint16_t distance_mm)
{
    if (!utils_distance_active(distance_mm))
        return 0;

    // Abaixo ou exatamente em 7 mm:
    // frequência mínima.
    if (distance_mm <= DISTANCE_MIN_MM)
        return AUDIO_MIN_HZ;

    // Entre 240 e 245 mm:
    // mantém frequência máxima.
    if (distance_mm >= DISTANCE_MAX_MM)
        return AUDIO_MAX_HZ;

    uint32_t frequency_range =
        AUDIO_MAX_HZ - AUDIO_MIN_HZ;

    uint32_t distance_range =
        DISTANCE_MAX_MM - DISTANCE_MIN_MM;

    uint32_t offset =
        (uint32_t)(distance_mm - DISTANCE_MIN_MM)
        * frequency_range
        / distance_range;

    return AUDIO_MIN_HZ + offset;
}
