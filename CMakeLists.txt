# For more information about build system see
# https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html
# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

set(COMPONENTS main) # "Trim" the build. Include the minimal set of components; main and anything it depends on.
# ui.conf holds the LVGL options written by the LVGL Editor. It is loaded after
# sdkconfig.defaults, so its values win. A SDKCONFIG_DEFAULTS given with -D or
# in the environment replaces this list.
if(NOT DEFINED SDKCONFIG_DEFAULTS AND NOT DEFINED ENV{SDKCONFIG_DEFAULTS})
    set(SDKCONFIG_DEFAULTS "sdkconfig.defaults;ui.conf")
endif()
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
add_compile_options("-Wno-attributes") # For LVGL code
project(display_lvgl_demos)
