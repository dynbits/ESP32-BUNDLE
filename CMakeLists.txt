cmake_minimum_required(VERSION 3.16.0)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

idf_build_set_property(MINIMAL_BUILD TRUE)

project(ESP32-BUNDLE
        VERSION 1.0
        LANGUAGES C)