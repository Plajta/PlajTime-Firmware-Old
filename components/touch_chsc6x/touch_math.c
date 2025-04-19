
#include "touch_math.h"
#include "touch_types.h"
#include <stdint.h>

touch_data_t touch_calculate_cords(uint8_t* buff){
    touch_data_t touch_data = {0,0,false};
    uint8_t sector_byte = buff[0];
    uint8_t x = buff[1];
    uint8_t y = buff[2];
    bool is_loosen = (sector_byte & (0x01 << LOOSE_BIT_INDEX));
    bool is_keep = (sector_byte & (0x01 << KEEP_BIT_INDEX));
    bool is_pressed = !is_loosen & !is_keep;
    bool is_high_x = (sector_byte & (0x01 << HIGH_X_BIT_INDEX));
    bool is_high_y = (sector_byte & (0x01 << HIGH_Y_BIT_INDEX));
    touch_data.x = (is_high_x * 0xFF) + x;
    touch_data.y = (is_high_y * 0xFF) + y;
    touch_data.pressed = is_keep ^ is_pressed;
    return touch_data;
}

bool are_touches_same(touch_data_t touchA, touch_data_t touchB){
    return (touchA.x == touchB.x && touchA.y == touchB.y && touchA.pressed == touchB.pressed);
}
