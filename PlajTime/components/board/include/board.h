#include "driver/i2c_types.h"
#include <soc/gpio_num.h>

#define SCL_GPIO 21
#define SDA_GPIO 8

#define DISPLAY_SPI_HOST    SPI2_HOST

#define DISPLAY_SPI_CLK (GPIO_NUM_6)
#define DISPLAY_SPI_DATA0   (GPIO_NUM_2)
#define DISPLAY_SPI_DATA1   (GPIO_NUM_7)
#define DISPLAY_SPI_DATA2   (GPIO_NUM_5)
#define DISPLAY_SPI_DATA3   (GPIO_NUM_4)

#define LCD_H_RES 466
#define LCD_V_RES 466

#define LCD_BIT_PER_PIXEL 24

void board_init(void);
