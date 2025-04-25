#ifndef CO5300_INIT_H
#define CO5300_INIT_H

#include "co5300_registers.h"

#define DELAY_MS(ms) vTaskDelay(pdMS_TO_TICKS(ms))

#define INIT_CMDS(send) \
    do { \
        send(ADDR_SELECT_PAGE, (uint8_t[]){0x00}, 1); \
        send(ADDR_CONTROL_SRAM, (uint8_t[]){0x80}, 1); \
        send(ADDR_SET_PIXEL_FORMAT, (uint8_t[]){0x77}, 1); \
        send(ADDR_CONTROL_TERING_PIN, (uint8_t[]){0x00}, 1); \
        send(ADDR_WRITE_CTRL, (uint8_t[]){0x20}, 1); \
        send(ADDR_SET_BRIGHTNESS, (uint8_t[]){0x00}, 1); \
        send(ADDR_WRITE_HBM, (uint8_t[]){0x00}, 1); \
        send(ADDR_ENABLE_HBM, (uint8_t[]){0x00}, 1); \
        send(ADDR_SET_COLUMN_START, (uint8_t[]){0x00, 0x08, 0x01, 0xD9}, 4); \
        send(ADDR_SET_ROW_START, (uint8_t[]){0x00, 0x00, 0x01, 0xD1}, 4); \
        send(ADDR_SET_SCAN_DIRECTION, (uint8_t[]){0b00001000}, 1); \
        send(ADDR_SLEEP_OUT, NULL, 0); \
        DELAY_MS(120); \
        send(ADDR_DISPLAY_ON, NULL, 0); \
    } while (0)


#endif
