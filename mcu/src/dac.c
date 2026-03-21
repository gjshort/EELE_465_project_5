#include <msp430fr2153.h>
#include <stdint.h>
#include <stdbool.h>
#include "dac.h"

/*
* DAC data packet structure for the MCP4801 (8-bit)
* (x = don't care)
*   |----------------- BYTE 1 ---------------||--------- BYTE 2 ---------|
*   [Write, x, Gain, Shutdown, D7, D6, D5, D4][D3, D2, D1, D0, x, x, x, x]
*
* Send Byte 1 (MSB) first
*/

// Write bit: 0 = Write to DAC
// In upper byte of frame sent to DAC
#define DAC_WRITE_BIT 0x80

// Gain bit: 1: Vo = (Vref   * D/4096)
//           0: Vo = (2 * Vref * D/4096)
// in upper byte of frame sent to DAC
#define DAC_GAIN_BIT 0x20

// Shutdown bit: 1 = Active mode
// In upper byte of frame sent to DAC
#define DAC_SHDN_BIT 0x10

static const uint8_t DAC_CONFIG_BITS = ~(DAC_WRITE_BIT) | DAC_GAIN_BIT | DAC_SHDN_BIT;

/**
 * Inits the chip select pin on the MSP for the DAC
 * CS is active low on MCP4801
 */
void init_dac_cs_pin()
{
    // Using P3.3
    P3SEL0 &= ~BIT3;    // Set to Digital IO
    P3SEL1 &= ~BIT3;
    P3DIR |= BIT3;      // Set as output
    P3OUT |= BIT3;      // Set output
}