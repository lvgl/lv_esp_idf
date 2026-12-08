idf_component_register(
    SRCS "display_lvgl_demos_main.c"
    INCLUDE_DIRS ".")

# The UI exported from the LVGL Editor ships a CMakeLists.txt that builds a
# `lib-ui` library. Use it when present; otherwise main runs the demo.
set(UI_DIR "${CMAKE_CURRENT_LIST_DIR}/../ui")
if(EXISTS "${UI_DIR}/CMakeLists.txt")
    message(STATUS "Found exported UI project in: ${UI_DIR}")
    add_subdirectory(${UI_DIR} ${CMAKE_CURRENT_BINARY_DIR}/ui)
    idf_component_get_property(lvgl_lib lvgl__lvgl COMPONENT_LIB)
    target_link_libraries(lib-ui PUBLIC ${lvgl_lib})
    # The exported code includes LVGL as "lvgl.h" only with this define.
    target_compile_definitions(lib-ui PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
    target_link_libraries(${COMPONENT_LIB} PRIVATE lib-ui)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE HAS_UI=1)
endif()
