/****************************************
*  Author:  Gabe Story
*    Date:  03.12.2026
*   Class:  EELE 465
* Purpose:  This is the c file for all LCD_driver
            functions
    
 **************************************************************/

 #include <msp430fr2153.h>
 #include <stdint.h>
 #include "LCD_Driver.h"

// Mapping LCD interface to MSP, 4-bit parallel mode. NO R/W pin, tied to gnd.
LCD_interface NH_LCD = {

    .RS = {&P2DIR, &P2OUT, BIT0},
     .E = {&P2DIR, &P2OUT, BIT1},
    .D4 = {&P2DIR, &P2OUT, BIT2},
    .D5 = {&P2DIR, &P2OUT, BIT3},
    .D6 = {&P4DIR, &P4OUT, BIT0},
    .D7 = {&P4DIR, &P4OUT, BIT1}

};

// Set pins high. Like just set the pins high; all the pins need to be high
void LCD_set_pin_high(LCD_pin *p) {

    *(p->port_dir) |= (p->bit_mask);
    *(p->port_out) |= (p->bit_mask);

}

// Now wait. Some pins might need to be low; maybe all pins need to be low
void LCD_set_pin_low(LCD_pin *p) {

    *(p->port_dir) |=  (p->bit_mask);
    *(p->port_out) &= ~(p->bit_mask);

}

// LCD enable latch pulse function
void LCD_pulse_enable() {

    LCD_set_pin_high(&NH_LCD.E);
             __delay_cycles(20);
     LCD_set_pin_low(&NH_LCD.E);

}

// LCD write bus, this handles arbitrary bit checking for data / commands 
void LCD_write_bus(uint8_t nibble) {

    /*** WE want to check each bit in our nibble,
    *    wich can be two things, 1 or 0. We use
    *    bit masking to check D7-D4 and set accordingly ***/

    if(nibble & 0x08) {
        LCD_set_pin_high(&NH_LCD.D7);           // if (0bXyyy & 0b1000) = 1, D7 = 1
    } else {                                    
         LCD_set_pin_low(&NH_LCD.D7);           // if (0bXyyy & 0b1000) = 0, D7 = 0
    }

    if(nibble & 0x04) {
        LCD_set_pin_high(&NH_LCD.D6);           // if (0byXyy & 0b0100) = 1, D6 = 1
    } else {                                    
         LCD_set_pin_low(&NH_LCD.D6);           // if (0byXyy & 0b0100) = 0, D6 = 0
    }

    if(nibble & 0x02) {
        LCD_set_pin_high(&NH_LCD.D5);           // if (0byyXy & 0b0010) = 1, D5 = 1
    } else {
         LCD_set_pin_low(&NH_LCD.D5);           // if (0byyXy & 0b0010) = 0, D5 = 0
    }

    if(nibble & 0x01) {
        LCD_set_pin_high(&NH_LCD.D4);           // if (0byyyX & 0b0001) = 1, D4 = 1
    } else {
         LCD_set_pin_low(&NH_LCD.D4);           // if (0byyyX & 0b0001) = 0, D4 = 0
    }
}

// Actual init nibble write to LCD
void LCD_write_init_nibble(uint8_t nibble) {

    LCD_write_bus(nibble);
    LCD_pulse_enable();

}

// Normal / arbitrary 4-bit write to use after init
void LCD_write_byte(uint8_t data, uint8_t rs) {

    // If rs = 1 for data set RS to 1, else set RS = 0 for command
    if(rs) {
        LCD_set_pin_high(&NH_LCD.RS);
    } else {
         LCD_set_pin_low(&NH_LCD.RS);
    }

    // Send upper nibble 
    LCD_write_bus(data >> 4);       // 0bXXXXyyyy --> 0b0000XXXX
          LCD_pulse_enable();       // latch that sucker

    // Mask and send lower nibble
    LCD_write_bus(data & 0x0F);     // 0bXXXXyyyy & 0b00001111 = 0b0000yyyy
            LCD_pulse_enable();     // latch that sucker

    __delay_cycles(600);            // ~37us

    /***  This makes generic writing to the LCD really simple
          this function takes input arguments 
          (i.e LCD_write_byte('A', 1) or LCD_write_byte(0x01, 0)) 
          and will parse it into a character or command ***/

}

// ACTUAL INIT TO 4 BIT MODE, if you don't include this in your file you're cooked
void LCD_init_4bit() {

     LCD_set_pin_low(&NH_LCD.E);        // Enable pin start low
    LCD_set_pin_low(&NH_LCD.RS);        // RS == 0 || Send commands twin

    __delay_cycles(640000);             // > 40ms wait on startup let LCD wakey wakey

    /*** Okay I learned that the MCU is running way faster
         than the LCD like the ST7066U is slow on startup
         so we gotta like brute force this thing to get into
         8-bit mode until it knows what its doing before we 
         go into 4-bit mode or else LCD init comes across as 
         garbled junk.
         Hence lines (120 - 130) ***/

    // Force 8-bit mode
    LCD_write_init_nibble(0x3);     // so yeah remember when we only wired D7-D4?
                                    // yeah kinda chopped but we can still send 8-bit mode command
                                    // by sending just the upper nibble since thats all we need (0x3 of 0x30)
           __delay_cycles(800);     // ~37us

    LCD_write_init_nibble(0x3);
           __delay_cycles(800);

    LCD_write_init_nibble(0x3);     // yo we gotta be in 8-bit mode by now, like we all stable and stuff now right?
           __delay_cycles(800);

    // Now enter 4-bit mode
    LCD_write_init_nibble(0x2);     // 0x2 = 0b00100000
           __delay_cycles(800);

    /*** Startup Commands ***/

    // 4-bit , 2 - line , 5x8 font
    LCD_write_byte(0x28, 0);        // 0x28 = 0b00101000
                                    // DL = 0 (4-bit), N = 1 (2-line), F = 0 (5x8 font)

    // Display ON
    LCD_write_byte(0x0E, 0);        // 0x0C = 0b00001100
                                    // D = 1 (display ON), C = 0 (no cursor), B = 0 (no blink)

    // Clear Display
    LCD_write_byte(0x01, 0);        // 0x01 = 0b00000001
      __delay_cycles(25000);        // ~1.5ms

    // Entry Mode
    LCD_write_byte(0x06, 0);        // 0x06 = 0b00000110 
}

    // Initialize main clk to 16MHz
    void init_CLK() {

    FRCTL0 = FRCTLPW | NWAITS_1;
    __bis_SR_register(SCG0);

    CSCTL3 = SELREF__REFOCLK;
    CSCTL1 = DCORSEL_5;
    CSCTL2 = FLLD_0 + 487;
    __delay_cycles(3);

    __bic_SR_register(SCG0);
    CSCTL4 = SELMS__DCOCLKDIV | SELA__REFOCLK;

}
