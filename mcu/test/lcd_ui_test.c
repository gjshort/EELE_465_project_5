#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "LCD_Driver.h"
#include "lcd_ui.h"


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


    LCD_clear();
    lcd_ui_write_pattern(0);
    lcd_ui_write_period(0.56);
    lcd_ui_write_temp(19.0);

    while(1) {}

    return 0;
}