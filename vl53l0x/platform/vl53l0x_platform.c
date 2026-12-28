#include "vl53l0x_platform.h"

#include "hardware/i2c.h"
#include "pico/stdlib.h"

#include <string.h>

#define VL53L0X_I2C_PORT i2c0

#define VL53L0X_SDA_PIN 0
#define VL53L0X_SCL_PIN 1

static int32_t i2c_write(
    uint8_t address,
    uint8_t reg,
    uint8_t *buffer,
    uint32_t count);

static int32_t i2c_read(
    uint8_t address,
    uint8_t reg,
    uint8_t *buffer,
    uint32_t count);


int32_t VL53L0X_comms_initialise(
    uint8_t comms_type,
    uint16_t comms_speed_khz)
{
    if (comms_type != I2C)
        return 1;

    i2c_init(
        VL53L0X_I2C_PORT,
        comms_speed_khz * 1000);

    gpio_set_function(
        VL53L0X_SDA_PIN,
        GPIO_FUNC_I2C);

    gpio_set_function(
        VL53L0X_SCL_PIN,
        GPIO_FUNC_I2C);

    gpio_pull_up(VL53L0X_SDA_PIN);
    gpio_pull_up(VL53L0X_SCL_PIN);

    return 0;
}

int32_t VL53L0X_comms_close(void)
{
    return 0;
}

VL53L0X_Error VL53L0X_WriteMulti(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint8_t *pdata,
    uint32_t count)
{
    if (i2c_write(
            Dev->I2cDevAddr,
            index,
            pdata,
            count) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

// ReadMUlti function
VL53L0X_Error VL53L0X_ReadMulti(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint8_t *pdata,
    uint32_t count)
{
    if (i2c_read(
            Dev->I2cDevAddr,
            index,
            pdata,
            count))
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

// iniciando a implementar os ultimos passos para de fato lermos algo do sensor
VL53L0X_Error VL53L0X_WrByte(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint8_t data)
{
    if (i2c_write(
            Dev->I2cDevAddr,
            index,
            &data,
            1) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_RdByte(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint8_t *data)
{
    if (i2c_read(
            Dev->I2cDevAddr,
            index,
            data,
            1) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_WrWord(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint16_t data)
{
    uint8_t buffer[2];

    buffer[0] = (uint8_t)(data >> 8);
    buffer[1] = (uint8_t)(data & 0xFF);

    if (i2c_write(
            Dev->I2cDevAddr,
            index,
            buffer,
            2) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_WrDWord(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint32_t data)
{
    uint8_t buffer[4];

    buffer[0] = (uint8_t)(data >> 24);
    buffer[1] = (uint8_t)(data >> 16);
    buffer[2] = (uint8_t)(data >> 8);
    buffer[3] = (uint8_t)(data & 0xFF);

    if (i2c_write(
            Dev->I2cDevAddr,
            index,
            buffer,
            4) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_RdWord(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint16_t *data)
{
    uint8_t buffer[2];

    if (i2c_read(
            Dev->I2cDevAddr,
            index,
            buffer,
            2) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    *data =
        ((uint16_t)buffer[0] << 8) |
        ((uint16_t)buffer[1]);

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_RdDWord(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint32_t *data)
{
    uint8_t buffer[4];

    if (i2c_read(
            Dev->I2cDevAddr,
            index,
            buffer,
            4) != 0)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    *data =
        ((uint32_t)buffer[0] << 24) |
        ((uint32_t)buffer[1] << 16) |
        ((uint32_t)buffer[2] << 8)  |
        ((uint32_t)buffer[3]);

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_UpdateByte(
    VL53L0X_DEV Dev,
    uint8_t index,
    uint8_t andData,
    uint8_t orData)
{
    uint8_t data;

    if (VL53L0X_RdByte(
            Dev,
            index,
            &data) != VL53L0X_ERROR_NONE)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    data = (data & andData) | orData;

    if (VL53L0X_WrByte(
            Dev,
            index,
            data) != VL53L0X_ERROR_NONE)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }

    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_PollingDelay(
    VL53L0X_DEV Dev)
{
    (void)Dev;

    VL53L0X_platform_wait_us(1000);

    return VL53L0X_ERROR_NONE;
}

//VL53L0X_Error VL53L0X_PollingDelay(
//    VL53L0X_DEV Dev)
//{
//    (void)Dev;
//
//    VL53L0X_platform_wait_us(1000);
//
//    return VL53L0X_ERROR_NONE;
//}
//

int32_t VL53L0X_platform_wait_us(
    int32_t wait_us)
{
    sleep_us(wait_us);

    return 0;
}

int32_t VL53L0X_wait_ms(
    int32_t wait_ms)
{
    sleep_ms(wait_ms);

    return 0;
}

int32_t VL53L0X_set_gpio(uint8_t level)
{
    (void)level;
    return 0;
}

int32_t VL53L0X_get_gpio(uint8_t *level)
{
    *level = 0;
    return 0;
}

int32_t VL53L0X_release_gpio(void)
{
    return 0;
}

int32_t VL53L0X_get_timer_frequency(
    int32_t *freq)
{
    *freq = 1000000;

    return 0;
}

int32_t VL53L0X_get_timer_value(
    int32_t *count)
{
    *count = (int32_t)time_us_64();

    return 0;
}


static int32_t i2c_write(
    uint8_t address,
    uint8_t reg,
    uint8_t *buffer,
    uint32_t count)
{
    uint8_t tx[65];

    tx[0] = reg;

    memcpy(&tx[1], buffer, count);

    if (i2c_write_blocking(
            VL53L0X_I2C_PORT,
            address,
            tx,
            count + 1,
            false) < 0)
        return 1;

    return 0;
}

static int32_t i2c_read(
    uint8_t address,
    uint8_t reg,
    uint8_t *buffer,
    uint32_t count)
{
    if (i2c_write_blocking(
            VL53L0X_I2C_PORT,
            address,
            &reg,
            1,
            true) < 0)
        return 1;

    if (i2c_read_blocking(
            VL53L0X_I2C_PORT,
            address,
            buffer,
            count,
            false) < 0)
        return 1;

    return 0;
}
