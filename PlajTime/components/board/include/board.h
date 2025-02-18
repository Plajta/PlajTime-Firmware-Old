#ifndef BOARD_H
#define BOARD_H

#include "esp_err.h"
#include <stdint.h>

#define LVGL_BUFFER 466*22*3

esp_err_t board_init(void);

#endif
