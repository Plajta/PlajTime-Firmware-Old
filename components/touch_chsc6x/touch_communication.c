#include "touch_communication.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "touch_chsc6x.h"
#include "touch_math.h"
#include "touch_types.h"
#include <stdint.h>

static i2c_master_dev_handle_t touch_dev_handle;

esp_err_t init_i2c_dev(i2c_master_bus_handle_t bus_handle){
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = TOUCH_I2C_ADDRESS,
        .scl_speed_hz = TOUCH_I2C_CLOCK,
    };
    return i2c_master_bus_add_device(bus_handle, &dev_cfg, &touch_dev_handle);
}

touch_data_t touch_get_data(void){
    uint8_t rx_buf[TOUCH_READ_POINT_LEN];
    i2c_master_receive(touch_dev_handle, rx_buf, TOUCH_READ_POINT_LEN, -1);
    return touch_calculate_cords(rx_buf);
}

esp_err_t touch_conf_gpio(){
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_POSEDGE,
        .pin_bit_mask = 1ULL<<TOUCH_INT_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = true
    };
    return gpio_config(&io_conf);
}

bool touch_int_is_up(){
    return !gpio_get_level(TOUCH_INT_GPIO);
}
