#ifndef BOARD_H
#define BOARD_H

#include "board_types.h"
#include "esp_err.h"

#define LVGL_BUFFER 466*22*3

void board_instance_init(void);
void setup_lvgl(void);
void board_minimal_init(board_t *board);
void board_components_minimal_init(void);
void board_components_full_init(void);
void board_poweroff();
void board_sleep_all_components();
void board_wakeup_all_components();

esp_err_t display_get_brightness(uint8_t *brightness); //redefine for access
esp_err_t display_set_brightness(uint8_t brightness);

#endif
