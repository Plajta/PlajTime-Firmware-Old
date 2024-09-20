#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "driver/gpio.h"

static const char *TAG = "QSPI Example";

#define LCD_HOST    SPI2_HOST

#define LCD_PIN_CS            (GPIO_NUM_15)
#define LCD_PIN_CLK           (GPIO_NUM_14)
#define LCD_PIN_DATA0         (GPIO_NUM_13)
#define LCD_PIN_DATA1         (GPIO_NUM_12)
#define LCD_PIN_DATA2         (GPIO_NUM_2)
#define LCD_PIN_DATA3         (GPIO_NUM_4)
#define LCD_PIN_RST           (GPIO_NUM_16)

#define LCD_H_RES   466
#define LCD_V_RES   466

#define LCD_BIT_PER_PIXEL   (24)


void initLSD(){

}

void app_main() {
    spi_bus_config_t lcd_bus_conf = {
        .sclk_io_num = LCD_PIN_CLK,
        .data0_io_num = LCD_PIN_DATA0,
        .data1_io_num = LCD_PIN_DATA1,
        .data2_io_num = LCD_PIN_DATA2,
        .data3_io_num = LCD_PIN_DATA3,
        .max_transfer_sz = LCD_H_RES * LCD_V_RES * LCD_BIT_PER_PIXEL / 8,
    };
    spi_bus_initialize(LCD_HOST, &lcd_bus_conf, SPI_DMA_CH_AUTO);
}
