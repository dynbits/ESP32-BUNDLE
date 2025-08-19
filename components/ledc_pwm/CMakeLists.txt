set(app_sources src/ledc_pwm.c)

idf_component_register(SRCS ${app_sources}
                       INCLUDE_DIRS include
                       PRIV_REQUIRES esp_driver_ledc esp_driver_spi)
