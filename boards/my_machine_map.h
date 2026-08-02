/*
 * Local five-axis experiment map.
 *
 * Start with the repository's CNC3040 five-axis map, then move the B-axis
 * step and direction signals away from PA9/PA10 so USART1 can be used.
 * Verify these pins against the actual PCB schematic before wiring hardware.
 */

#pragma once

#include "cnc3040_map.h"

#undef M4_STEP_PORT
#define M4_STEP_PORT            GPIOD
#undef M4_STEP_PIN
#define M4_STEP_PIN             15
#undef M4_DIRECTION_PORT
#define M4_DIRECTION_PORT       GPIOE
#undef M4_DIRECTION_PIN
#define M4_DIRECTION_PIN        1

#undef BOARD_NAME
#define BOARD_NAME              "STM32F407 5-axis lab"
#undef BOARD_URL
#define BOARD_URL               "local"
