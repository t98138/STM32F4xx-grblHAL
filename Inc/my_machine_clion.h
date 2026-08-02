#pragma once

/* Experimental CLion profile for an STM32F407 board with an 8 MHz HSE. */
/*
 * This profile is intentionally configured as a five-axis CNC experiment:
 * X/Y/Z/A/B, using the repository's CNC3040 five-axis map.
 *
 * IMPORTANT: the map is a learning/compile baseline, not the final map for
 * the user's PCB. Verify every pin against the schematic before connecting
 * drivers, spindle or limit switches.
 */

#define N_AXIS                  5
#define AXIS_REMAP_ABC2UVW     0       // Use X/Y/Z/A/B axis letters.
#define BOARD_MY_MACHINE               // Local five-axis map with B-axis override.

// Keep the first experiment small and easy to diagnose.
#define OPENPNP_ENABLE         0
#define TRINAMIC_ENABLE        0
#define USB_SERIAL_CDC         0
#define SERIAL_PORT            1       // USART1: PA9/PA10, freed from the B axis below.
#define ETHERNET_ENABLE        0
#define WEBUI_ENABLE           0
#define SDCARD_ENABLE          0

// Enable an 8-entry persistent tool table for T/M6 and G43 H tool length offsets.
// The tool table is stored in the driver's non-volatile settings storage.
#define N_TOOLS                8
#define TOOL_LENGTH_OFFSET_AXIS 2       // Z axis: X=0, Y=1, Z=2.

// Basic machine functions retained for the first hardware tests.
// Probe is enabled by default and is mapped by cnc3040_map.h.
#define REPORT_ECHO_LINE_RECEIVED 1    // Show the received G-code while debugging.
