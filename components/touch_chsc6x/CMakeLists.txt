idf_component_register(SRCS "touch_chsc6x.c" "touch_communication.c" "touch_math.c"
                    INCLUDE_DIRS "include"
                    REQUIRES driver esp_driver_i2c lvgl
                    )
