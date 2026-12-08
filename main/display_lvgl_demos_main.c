/*
 * SPDX-FileCopyrightText: 2021-2023 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_idf_version.h"

#include "bsp/esp-bsp.h"

#if HAS_UI
/* Header exported by the LVGL Pro Editor into the ui/ folder */
#include "ui.h"
#else
#include "lv_demos.h"
#endif

#if CONFIG_IDF_TARGET_ESP32P4 && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(6, 1, 0)
#include "hal/cache_ll.h"
/* P4 L1 D-cache livelock, espressif/esp-idf#19369: IDF 6.1 sets undef_op = 2, go back to 0 */
__attribute__((constructor(101))) static void p4_l1_dcache_round_robin(void)
{
    cache_ll_preload_set_strategy(1, CACHE_TYPE_DATA, CACHE_LL_ID_ALL, CACHE_LL_PRELOAD_UNTIL_FETCH_DONE);
}
#endif

static char *TAG = "app_main";

#define LOG_MEM_INFO    (0)

void app_main(void)
{
    /* Initialize display and LVGL */
    bsp_display_start();

#if CONFIG_BSP_DISPLAY_LVGL_AVOID_TEAR
    ESP_LOGI(TAG, "Avoid lcd tearing effect");
#if CONFIG_BSP_DISPLAY_LVGL_FULL_REFRESH
    ESP_LOGI(TAG, "LVGL full-refresh");
#elif CONFIG_BSP_DISPLAY_LVGL_DIRECT_MODE
    ESP_LOGI(TAG, "LVGL direct-mode");
#endif
#endif

    /* Set display brightness to 100% */
    bsp_display_backlight_on();

    bsp_display_lock(0);
#if HAS_UI
    /* Initialize the UI exported from the LVGL Pro Editor.
     * "A:" is the path of the file-based assets (images, fonts), if any. */
    ESP_LOGI(TAG, "Display the UI");
    ui_init("A:");

    /* Load one of your screens, e.g.:
     *     lv_screen_load(screen_1_create());
     */
#else
    /* No UI exported yet: run the widgets demo.
     * Export your UI from the LVGL Pro Editor into ui/ to see it here.
     * For another demo (music, benchmark, ...) enable it in menuconfig and
     * call it here instead. */
    ESP_LOGI(TAG, "Display LVGL demo");
    lv_demo_widgets();
#endif
    bsp_display_unlock();

#if LOG_MEM_INFO
    static char buffer[128];    /* Make sure buffer is enough for `sprintf` */
    while (1) {
        sprintf(buffer, "   Biggest /     Free /    Total\n"
                "\t  SRAM : [%8d / %8d / %8d]\n"
                "\t PSRAM : [%8d / %8d / %8d]",
                heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
                heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                heap_caps_get_total_size(MALLOC_CAP_INTERNAL),
                heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM),
                heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
                heap_caps_get_total_size(MALLOC_CAP_SPIRAM));
        ESP_LOGI("MEM", "%s", buffer);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
#endif
}
