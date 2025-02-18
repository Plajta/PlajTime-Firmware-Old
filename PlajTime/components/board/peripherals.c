#include "driver/spi_common.h"
#include "driver/i2c_master.h"
#include "board.h"
#include "utils_module.h"
#include "esp_timer.h"
#include "nvs_flash.h"
void board_init_spi(void) {
    spi_bus_config_t spi_bus_conf = {
        .sclk_io_num = BOARD_SPI_CLK,
        .data0_io_num = BOARD_SPI_DATA0,
        .data1_io_num = BOARD_SPI_DATA1,
        .data2_io_num = BOARD_SPI_DATA2,
        .data3_io_num = BOARD_SPI_DATA3,
        .max_transfer_sz = LCD_H_RES * LCD_V_RES * LCD_BIT_PER_PIXEL / 8,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(DISPLAY_SPI_HOST, &spi_bus_conf, SPI_DMA_CH_AUTO));
}

i2c_master_bus_handle_t board_init_i2c(void) {
    i2c_master_bus_config_t i2c_bus_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = 0,
        .scl_io_num = SCL_GPIO,
        .sda_io_num = SDA_GPIO,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t i2c_bus_handle;
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_bus_config, &i2c_bus_handle));
    return i2c_bus_handle;
}

void pic_create_periodic_timer(esp_timer_cb_t battery_meassure_init){
    const esp_timer_create_args_t battery_adc_timer_args = {
        .callback = battery_meassure_init,
        .name = "battery_meassure"
    };
    esp_timer_handle_t battery_adc_timer = NULL;
    ESP_ERROR_CHECK(esp_timer_create(&battery_adc_timer_args, &battery_adc_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(battery_adc_timer, MS_TO_US(BATTERY_ASK_PERIOD_MS)));
}


esp_err_t init_nvs(){
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    return ret;
}
