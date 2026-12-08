# LVGL under ESP-IDF demonstration project

## Overview

The **lv_esp_idf** presents a common way of building LVGL applications on top 
of the ESP-IDF structure. This project is intended to serve as a reference
for users that just wanted to dive in the application code while they
abstract the project set-up complexities.

The main application will set-up the LVGL, plus the display and touch driver (if any),
then it will run your UI exported from the LVGL Pro Editor, or the LVGL widgets demo.

## Supported Boards

The board's display and touch drivers come from Espressif's BSP (board support
package). Add your board's BSP once with `idf.py add-dependency`. It is written
into [main/idf_component.yml](main/idf_component.yml), which already pins
LVGL 9.6.0. Boards other than the ESP32-S3 ones also need `idf.py set-target`
first.

| Board | Add the BSP | Target |
|-------|-------------|--------|
| ESP32-S3-BOX-3 | `idf.py add-dependency "espressif/esp-box-3"` | `esp32s3` (default) |
| ESP32-S3-EYE | `idf.py add-dependency "espressif/esp32_s3_eye"` | `esp32s3` (default) |
| ESP32-S3-Korvo-2 | `idf.py add-dependency "espressif/esp32_s3_korvo_2"` | `esp32s3` (default) |
| ESP32-S3-LCD-EV-Board | `idf.py add-dependency "espressif/esp32_s3_lcd_ev_board"` | `esp32s3` (default) |
| M5Stack Dial | `idf.py add-dependency "espressif/m5dial"` | `esp32s3` (default) |
| M5Stack CoreS3 | `idf.py add-dependency "espressif/m5stack_core_s3"` | `esp32s3` (default) |
| ESP32-P4-Function-EV-Board | `idf.py add-dependency "espressif/esp32_p4_function_ev_board"` | `idf.py set-target esp32p4` |
| ESP32-S31-Korvo-1 | `idf.py add-dependency "espressif/esp32_s31_korvo_1"` | `idf.py --preview set-target esp32s31` (needs ESP-IDF master) |

For a custom board or a display wired to a development board, add the generic
BSP with `idf.py add-dependency "espressif/esp_bsp_generic"`, and set the display
and its pins in `idf.py menuconfig` under
`Component config → Board Support Package (generic) → Display`.

## Getting started

There are currently two ways of using this repository, via the [LVGL Pro Editor](https://lvgl.io/pro), 
or configuring it as regular ESP-IDF project, for the latter this documentation will
cover the command line method, however the user can set this repo using the 
[Espressif IDE](https://docs.espressif.com/projects/espressif-ide/en/latest/index.html). 

### Using the LVGL Pro Editor

* Create a new project in the LVGL Pro Editor, pick your board and the LVGL options,
  see [Configuration](#configuration).
* Set up [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/get-started/index.html)
  and follow the board's Getting Started steps in the Editor. They include the
  board's `idf.py add-dependency` command.

### Using the regular ESP-IDF project method
 
* First of all you need [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/get-started/index.html).

* Clone this repository on your preferred folder.
* Set the IDF environment: `$ . /path/to/esp-idf/export.sh` (ESP-IDF v5.x), or `$ source ~/.espressif/tools/activate_idf_<version>.sh` (ESP-IDF v6.x installed with the ESP-IDF Installation Manager)
* Go to this project root: `$ cd /path/to/this/repo`
* For a board that is not an ESP32-S3, set the target first, see the table above: `$ idf.py set-target <esp32xxx>`
* Add your board's BSP, see the table above, for example: `$ idf.py add-dependency "espressif/esp-box-3"`

## Building and Flashing

After setting up this project using either the LVGL Pro Editor or the Espressif tools, you
should be able to build and flash the application following the steps:

* Set the IDF environment: `$ . /path/to/esp-idf/export.sh` (ESP-IDF v5.x), or `$ source ~/.espressif/tools/activate_idf_<version>.sh` (ESP-IDF v6.x installed with the ESP-IDF Installation Manager)
* Update the project for your target if it is not already: `$ idf.py set-target <esp32xxx>`
* Issue the build: `$ idf.py build`
* For flashing use the flash command: `$ idf.py flash`
* Optionally the user can select the port: `$ idf.py -p <COM or TTY port> flash`
* After flashing you can launch the console: `$ idf.py monitor`
* Optionally the user can concatenate these commands into a single one: `idf.py -p <COM or TTY port> build flash monitor`

## Make it your own

Design your UI in the [LVGL Pro Editor](https://lvgl.io/pro) and export the C
code into the `ui/` folder. When `ui/CMakeLists.txt` exists, the build links
the UI and [main/display_lvgl_demos_main.c](main/display_lvgl_demos_main.c)
calls `ui_init()`. To show a screen, uncomment the example call there and use
your screen's create function:

```c
lv_screen_load(your_screen_create());
```

Until `ui/CMakeLists.txt` exists, the widgets demo runs. To run another LVGL
demo, such as music or benchmark, enable it in `idf.py menuconfig` and call it,
for example `lv_demo_music()`, instead of `lv_demo_widgets()` in `main.c`.

## Configuration

The configuration is split into two kinds of files. ESP-IDF loads them in this
order, so a later file wins:

1. [`sdkconfig.defaults`](sdkconfig.defaults): ESP-IDF and port settings, such
   as PSRAM, FreeRTOS and LVGL's OS and memory setup.
   `sdkconfig.defaults.<target>` adds settings for one chip.
2. [`ui.conf`](ui.conf): LVGL options, such as demos and monitors.

When you create a project with the LVGL Pro Editor, you pick options, and the
Editor overwrites `ui.conf` with them. It builds the file from
[`configs/esp_idf.defconfig`](configs/esp_idf.defconfig) and the options in
[`configs/fragments/`](configs/fragments/) (performance monitor, logging,
asserts, redraw debug). The default `ui.conf` is `esp_idf.defconfig` plus the
performance monitor and two fonts for the widgets demo.

These files only take effect when `sdkconfig` is created. After that, change
the configuration with `idf.py menuconfig`, or delete `sdkconfig` to start over.

## More information

The LVGL documentation page has a dedicated section for the Espressif chips integration. If the user wants to get more information about the integration details or tips and tricks about LVGL
under Espressif chips visit [Espressif section of LVGL documentation](https://lvgl.io/docs/open/integration/chip_vendors/espressif).
