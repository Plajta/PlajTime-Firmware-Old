#ifndef TOUCH_MATH_H
#define TOUCH_MATH_H

#include "touch_types.h"
#include <stdint.h>

#define TOUCH_PRESSED_MASK 0x01
#define SECTOR_BASE_MASK 0xF0
#define SECTOR_OFFSET 0x10
#define SECTOR_STEP 0x40
#define HIGH_X_INDEX_MASK 0b01
#define HIGH_Y_INDEX_MASK 0b10
#define LOW_CORD_MAX_VAL 0b10
#define COORD_HIGH_BYTE_VALUE 0xFF

touch_data_t touch_calculate_cords(uint8_t* buff);
bool are_touches_same(touch_data_t touchA, touch_data_t touchB);

#endif // TOUCH_MATH_H
