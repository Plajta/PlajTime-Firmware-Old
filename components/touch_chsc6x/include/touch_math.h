#ifndef TOUCH_MATH_H
#define TOUCH_MATH_H

#include "touch_types.h"
#include <stdint.h>

#define LOOSE_BIT_INDEX 5
#define KEEP_BIT_INDEX 5
#define HIGH_X_BIT_INDEX 6
#define HIGH_Y_BIT_INDEX 7

touch_data_t touch_calculate_cords(uint8_t* buff);
bool are_touches_same(touch_data_t touchA, touch_data_t touchB);

#endif // TOUCH_MATH_H
