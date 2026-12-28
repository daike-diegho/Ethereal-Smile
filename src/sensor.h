// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Interface pública do sensor

#ifndef SENSOR_H
#define SENSOR_H

#include <stdbool.h>
#include <stdint.h>

bool sensor_init(void);
uint16_t sensor_read_mm(void);

#endif
