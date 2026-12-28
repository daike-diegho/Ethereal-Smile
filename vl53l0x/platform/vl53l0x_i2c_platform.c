#include "vl53l0x_i2c_platform.h"

#include "hardware/i2c.h"
#include "pico/stdlib.h"

#define VL53_I2C i2c0

#define VL53_SDA_PIN 0
#define VL53_SCL_PIN 1


int32_t VL53L0X_comms_initialise(
    uint8_t comms_type,
    uint16_t comms_speed_khz)
{
    (void)comms_type;

    i2c_init(VL53_I2C, comms_speed_khz * 1000);

    gpio_set_function(VL53_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(VL53_SCL_PIN, GPIO_FUNC_I2C);

    gpio_pull_up(VL53_SDA_PIN);
    gpio_pull_up(VL53_SCL_PIN);

    return 0;
}

int32_t VL53L0X_comms_close(void)
{
    i2c_deinit(VL53_I2C);
    return 0;
}

int32_t VL53L0X_write_multi(
    uint8_t address,
    uint8_t index,
    uint8_t *pdata,
    int32_t count)
{
    uint8_t buffer[65];

    buffer[0] = index;

    for(int i=0;i<count;i++)
        buffer[i+1] = pdata[i];

    int r = i2c_write_blocking(
        VL53_I2C,
        address,
        buffer,
        count + 1,
        false);

    return (r < 0);
}

int32_t VL53L0X_read_multi(
    uint8_t address,
    uint8_t index,
    uint8_t *pdata,
    int32_t count)
{
    int r;

    r = i2c_write_blocking(
            VL53_I2C,
            address,
            &index,
            1,
            true);

    if(r < 0)
        return 1;

    r = i2c_read_blocking(
            VL53_I2C,
            address,
            pdata,
            count,
            false);

    return (r < 0);
}

int32_t VL53L0X_write_byte(
    uint8_t address,
    uint8_t index,
    uint8_t data)
{
    return VL53L0X_write_multi(
        address,
        index,
        &data,
        1);
}

int32_t VL53L0X_write_word(
    uint8_t address,
    uint8_t index,
    uint16_t data)
{
    uint8_t buffer[2];

    buffer[0] = (data >> 8) & 0xFF;
    buffer[1] = data & 0xFF;

    return VL53L0X_write_multi(
        address,
        index,
        buffer,
        2);
}

int32_t VL53L0X_write_dword(
    uint8_t address,
    uint8_t index,
    uint32_t data)
{
    uint8_t buffer[4];

    buffer[0] = (data >> 24) & 0xFF;
    buffer[1] = (data >> 16) & 0xFF;
    buffer[2] = (data >> 8) & 0xFF;
    buffer[3] = data & 0xFF;

    return VL53L0X_write_multi(
        address,
        index,
        buffer,
        4);
}

int32_t VL53L0X_read_byte(
    uint8_t address,
    uint8_t index,
    uint8_t *pdata)
{
    return VL53L0X_read_multi(
        address,
        index,
        pdata,
        1);
}

int32_t VL53L0X_read_word(
    uint8_t address,
    uint8_t index,
    uint16_t *pdata)
{
    uint8_t buffer[2];

    int32_t status = VL53L0X_read_multi(
        address,
        index,
        buffer,
        2);

    if(status)
        return status;

    *pdata =
        ((uint16_t)buffer[0] << 8) |
         buffer[1];

    return 0;
}

int32_t VL53L0X_read_dword(
    uint8_t address,
    uint8_t index,
    uint32_t *pdata)
{
    uint8_t buffer[4];

    int32_t status = VL53L0X_read_multi(
        address,
        index,
        buffer,
        4);

    if(status)
        return status;

    *pdata =
        ((uint32_t)buffer[0] << 24) |
        ((uint32_t)buffer[1] << 16) |
        ((uint32_t)buffer[2] << 8)  |
         buffer[3];

    return 0;
}

int32_t VL53L0X_platform_wait_us(int32_t wait_us)
{
    sleep_us(wait_us);
    return 0;
}

int32_t VL53L0X_wait_ms(int32_t wait_ms)
{
    sleep_ms(wait_ms);
    return 0;
}

int32_t VL53L0X_set_gpio(uint8_t level)
{
    (void)level;
    return 0;
}

int32_t VL53L0X_get_gpio(uint8_t *plevel)
{
    *plevel = 1;
    return 0;
}

int32_t VL53L0X_release_gpio(void)
{
    return 0;
}

int32_t VL53L0X_cycle_power(void)
{
    return 0;
}
