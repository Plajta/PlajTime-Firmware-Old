#ifndef BOARD_H
#define BOARD_H

#define LVGL_BUFFER 466*22*3

void board_instance_init(void);
void setup_lvgl(void);
void board_minimal_init(void);
void board_components_minimal_init(void);
void board_components_full_init(void);
#endif
