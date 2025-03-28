#ifndef BUTTON_H
#define BUTTON_H

#include "esp_err.h"
#include "board_button_types.h"

#define BTN_GPIO GPIO_NUM_3
#define BUTTON_TASK_STACK_SIZE 2048
#define BUTTON_COOLDOWN_MS CONFIG_BUTTON_COOLDOWN_MS
#define BUTTON_HOLD_MS CONFIG_BUTTON_HOLD_MS

esp_err_t button_init(button_callback_t callback);

#endif
