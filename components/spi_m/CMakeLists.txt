set(app_sources src/spi_m.c)

idf_component_register(SRCS ${app_sources}
                       INCLUDE_DIRS include
                       PRIV_REQUIRES esp_driver_spi)
