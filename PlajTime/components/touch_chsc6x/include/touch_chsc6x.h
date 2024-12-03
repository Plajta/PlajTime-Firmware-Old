#ifndef TOUCH_CHSC6X_H
#define TOUCH_CHSC6X_H
#include "driver/i2c_types.h"
#include "indev/lv_indev.h"

#define TOUCH_INT_GPIO GPIO_NUM_0
#define TOUCH_I2C_ADDRESS 0x2E
#define TOUCH_I2C_CLOCK 100000

#define TOUCH_READ_LEN 5
#define ADR_READ_CORDS 0x5D


struct TouchData{
    int x;
    int y;
    bool pressed;
};

void touch_init(i2c_master_bus_handle_t bus_handle);
void touch_set_callback(void (*cb)(), void* args);
struct TouchData touch_get_data(void);
void touch_lvgl_cb (lv_indev_t * indev, lv_indev_data_t * data);
#endif
