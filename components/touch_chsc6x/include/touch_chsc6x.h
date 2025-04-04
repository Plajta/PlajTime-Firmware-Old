#ifndef TOUCH_CHSC6X_H
#define TOUCH_CHSC6X_H

#include "driver/i2c_types.h"
#include "esp_err.h"
#include "indev/lv_indev.h"
#include "touch_types.h"

#define TOUCH_INT_GPIO GPIO_NUM_0
#define TOUCH_I2C_ADDRESS 0x2E
#define TOUCH_I2C_CLOCK 100000

#define TOUCH_TASK_STACK_SIZE 5120

#define IRQ_QUEUE_SIZE 10
#define TOUCH_LVGL_QUEUE_SIZE 32

esp_err_t touch_init(i2c_master_bus_handle_t bus_handle);
void touch_set_callback(void (*cb)(), void* args);
touch_data_t touch_get_data(void);
void touch_lvgl_cb (lv_indev_t * indev, lv_indev_data_t * data);
void touch_sleep(void);
void touch_wakeup(void);

#endif // TOUCH_CHSC6X_H
