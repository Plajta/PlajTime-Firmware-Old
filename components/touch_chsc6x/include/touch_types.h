#ifndef TOUCH_TYPES_H
#define TOUCH_TYPES_H

#include <stdbool.h>

struct{
    int x;
    int y;
    bool pressed;
} typedef touch_data_t;

#endif // TOUCH_TYPES_H
