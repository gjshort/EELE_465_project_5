/****************************************
*  Author:  Gabe Story
*    Date:  03.12.2026
*   Class:  EELE 465
* Purpose:  This is the header file for all LCD_driver
            functionality.
    
 **************************************************************/

#include    <msp430fr2153.h>
#include    <stdint.h>

#pragma once

// Struct for pin dir/out and bitmask
typedef struct {

    volatile    uint8_t *port_dir;      // pointer to PxDIR
    volatile    uint8_t *port_out;      // pointer to PxOUT
                uint8_t  bit_mask;      // BITx select

} LCD_pin;

// Struct for specific interfacing w/ NH LCD
typedef struct {

    LCD_pin RS;
    LCD_pin  E;
    LCD_pin D4;
    LCD_pin D5;
    LCD_pin D6;
    LCD_pin D7;

} LCD_interface;
