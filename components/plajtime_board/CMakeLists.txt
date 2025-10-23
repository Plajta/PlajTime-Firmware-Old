idf_component_register(SRCS "plajtime_board.c" "button.c" "peripherals.c" "plajtime_battery.c"
                    INCLUDE_DIRS "include"
                    REQUIRES esp_driver_spi esp_driver_i2c esp_timer
                    )
