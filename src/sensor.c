// ==================================== \\
// ============== DHD-XS ============== \\
// ==================================== \\
//
// Driver do sensor VL53L0X.
//
// Responsavel exclusivamente pelo VL53L0X
// obs: Internamente ele chama a API da ST
//
// Este módulo encapsula completamente a API da ST.
// Nenhum outro arquivo do projeto deve conhecer a API
// oficial do fabricante.
#include "sensor.h"

#include "config.h"

#include "vl53l0x_api.h"
#include "vl53l0x_platform.h"

static VL53L0X_Dev_t sensor;

bool sensor_init(void)
{
    sensor.I2cDevAddr = 0x29;
    sensor.comms_type = I2C;
    sensor.comms_speed_khz = 400;

    if (VL53L0X_comms_initialise(
            sensor.comms_type,
            sensor.comms_speed_khz) != 0)
    {
        return false;
    }

    uint8_t model_id;

    if (VL53L0X_RdByte(
            &sensor,
            0xC0,
            &model_id) != VL53L0X_ERROR_NONE)
    {
        return false;
    }

    printf("Model ID = 0x%02X\n", model_id);

    if (VL53L0X_DataInit(&sensor) != VL53L0X_ERROR_NONE)
        return false;

    if (VL53L0X_StaticInit(&sensor) != VL53L0X_ERROR_NONE)
        return false;

    uint8_t VhvSettings;
    uint8_t PhaseCal;

    if (VL53L0X_PerformRefCalibration(
            &sensor,
            &VhvSettings,
            &PhaseCal) != VL53L0X_ERROR_NONE)
        return false;

    uint32_t refSpadCount;
    uint8_t isApertureSpads;

    if (VL53L0X_PerformRefSpadManagement(
            &sensor,
            &refSpadCount,
            &isApertureSpads) != VL53L0X_ERROR_NONE)
        return false;

    if (VL53L0X_SetDeviceMode(
            &sensor,
            VL53L0X_DEVICEMODE_SINGLE_RANGING) != VL53L0X_ERROR_NONE)
        return false;

    return true;
}

uint16_t sensor_read_mm(void)
{
    VL53L0X_RangingMeasurementData_t measurement;

    if (VL53L0X_PerformSingleRangingMeasurement(
            &sensor,
            &measurement)
        != VL53L0X_ERROR_NONE)
    {
        return 0;
    }

    return measurement.RangeMilliMeter;
}
