#pragma once

/* First CLion build profile for an STM32F407 board with an 8 MHz HSE. */
/*
 * No BOARD_* symbol is selected yet, so driver.h uses generic_map.h.
 * This is only a compile baseline. It is not the final pin map for the
 * user's development board.
 */

#define N_AXIS             3
#define OPENPNP_ENABLE     1
#define TRINAMIC_ENABLE    0

#define USB_SERIAL_CDC     0
#define ETHERNET_ENABLE    0
#define WEBUI_ENABLE       0
#define SDCARD_ENABLE      0
