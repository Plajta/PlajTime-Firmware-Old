
#include "touch_math.h"
#include "touch_types.h"
#include <stdint.h>

touch_data_t touch_calculate_cords(uint8_t* buff){
    touch_data_t touch_data = {0,0,false};
    uint8_t sector_byte = buff[0];
    uint8_t x = buff[1];
    uint8_t y = buff[2];
    touch_data.pressed = sector_byte & TOUCH_PRESSED_MASK;
    uint8_t sector_base = sector_byte & SECTOR_BASE_MASK;
    int sector_index = (sector_base - SECTOR_OFFSET) / SECTOR_STEP;
    bool is_high_x = (sector_index & HIGH_X_INDEX_MASK);
    bool is_high_y = (sector_index & HIGH_Y_INDEX_MASK);
    touch_data.x = (is_high_x * 0xFF) + x;
    touch_data.y = (is_high_y * 0xFF) + y;
    return touch_data;
}

bool are_touches_same(touch_data_t touchA, touch_data_t touchB){
    return (touchA.x == touchB.x && touchA.y == touchB.y && touchA.pressed == touchB.pressed);
}
