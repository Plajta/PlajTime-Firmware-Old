#ifndef TOUCH_COMMUNICATION_H
#define TOUCH_COMMUNICATION_H

#include "driver/i2c_types.h"
#include "esp_err.h"
#include "touch_types.h"
#include <stdbool.h>

#define TOUCH_READ_LEN 5
#define ADR_READ_CORDS 0x5D
#define TOUCH_READ_POINT_LEN 3
#define TOUCH_BUF_COUNT 64

esp_err_t init_i2c_dev(i2c_master_bus_handle_t bus_handle);
touch_data_t touch_get_data(void);
esp_err_t touch_conf_gpio();
bool touch_int_is_up();

#endif // TOUCH_COMMUNICATION_H
