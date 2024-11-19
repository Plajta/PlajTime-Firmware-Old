idf_component_register(SRCS "PlajTime.c"
                    INCLUDE_DIRS "."
                    REQUIRES driver
                    PRIV_REQUIRES amoled_co5300 i2c
                    )
