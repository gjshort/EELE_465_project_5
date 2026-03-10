# Project 5 Notes

### WE ARE GOING TO USE 4-BIT MODE ON THE LCD !!

## For Testing

* Wire up LCD contrast control pin to potentiometer until GUI control is working

## GABE --> Basic Functionality Tests & Driver features

* These are separate and can just be test programs where we videotape the LCD performing the specified actions.

## GABE --> LCD Driver

* Implement 4-bit control of LCD
* Provide an interface to do roughly the following:
	* lcd_send_command()
		* lcd_clear()
		* lcd_home()
		* lcd_set_ddram_addr()
		* lcd_set_cgram_addr()
		* any others deemed necessary
	* lcd_write_byte()
	* lcd_write_string()
* Create a sick custom character to be stored in CGRAM that will be displayed in the upper right corner of our display.
	* To get really fancy, create 3-4 characters that can be cycled through to create a "moving" image.

## GRIFFIN --> LCD Contrast Control

* Add widget to GUI for LCD contrast slider bar
* Add contrast value output logic to GUI program
* Add UART message structure for contrast value in MCU code

## GRIFFIN --> LCD Messages

* LED Pattern: LUT of strings that are accessed by an offset value according to the pattern number
	* "Toggle" , "Up Counter" , "In and Out" , "Down Counter" , "Rotate Left" , "Fill Right"
* LED Period:  "Period = " + "x.xx" + " s" 
	* x.x is the period in ASCII
* Temperature: "xx.x" + " ^C"
	* xx.x is the temp in ASCII
* Window size: "N = " + "xx" 
	* xx is the window size in ASCII (leading 0 for single digit)
* Date & time: "HH:MM:SS mm/dd/yy"
