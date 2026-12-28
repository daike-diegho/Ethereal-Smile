// this header file will ALSO be used for the Nexus Plexus advancment (... will be added in Ethereal Smile Version 2)
// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Conversão dos dados da aplicação.

#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stdbool.h>

bool utils_distance_active(uint16_t distance_mm);

uint8_t utils_distance_to_brightness(
    uint16_t distance_mm);

uint32_t utils_distance_to_frequency(
    uint16_t distance_mm);

#endif
