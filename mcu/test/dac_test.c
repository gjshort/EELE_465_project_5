#include <msp430fr2153.h>
#include <stdint.h>
#include <stdbool.h>
#include "eUSCI.h"
#include "utils.h"
#include "dac.h"
#include "gpio.h"

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    // --------- INIT -----------
    init_CLK();
    init_SPI();
    init_gpio(); // Add func for CS pin

    // Final Init 
    PM5CTL0 &= ~LOCKLPM5;
    __enable_interrupt();

    while(1)
    {

    }
}