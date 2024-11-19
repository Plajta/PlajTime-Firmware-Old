#ifndef I2C_H
#define I2C_H

#include "driver/i2c_types.h"

#define SCL_GPIO 21
#define SDA_GPIO 8

i2c_master_bus_handle_t init_i2c(void);

#endif
