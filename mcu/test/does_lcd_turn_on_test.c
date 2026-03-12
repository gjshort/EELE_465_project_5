/****************************************
*  Author:  Gabe Story
*    Date:  03.12.2026
*   Class:  EELE 465
* Purpose:  I don't even know if this sucker turns on or not
            if it does, hell yeah lets write some characters
    
 **************************************************************/

#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "LCD_Driver.h"


int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    // Init to 16MHz
    init_CLK();

    // LCD startup / init | 4-bit, 2-line operation for now
    LCD_init_4bit();

    // Disable low-power mode
    PM5CTL0 &= ~LOCKLPM5;

    LCD_write_byte('A', 1);

    while(1) {}

    return 0;
}