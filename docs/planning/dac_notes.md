# DAC: MCP4801 - 8 bit

### Notes
* 0-2.048 or 0-4.096 Volts
* All SPI timing in the ns range, so no need for delays
* Configure MSP to use MSB first, CLK output

## SPI write
- Mode 00 --> SCK idles low
- Send CS low
- Write 16 bits (MSB first)
	- Split into two 8-bit frames
- Send CS high


## Data packet
```c
[0, x, GAIN, 1, {8 data bits}, x,x,x,x]

// 0: write to DAC
#define DAC_WRITE_BIT 0x80

// 1: Vo = (Vref   * D/4096)
// 0: Vo = (2 * Vref * D/4096)
// (in upper byte of frame)
#define DAC_GAIN_BIT  0x20

// 1: Active mode
// (in upper byte of frame)
#define DAC_SHDN_BIT  0x10

static const uint8_t config_bits = DAC_SHDN_BIT & ~(DAC_WRITE_BIT)
```

```c
dac_write_frame(uint8_t data)
{
	// Pack config bits and upper nibble of data into 
	// upper and lower nibbles of packet, respectively.
	uint8_t data_upper_nibble = (data & 0xF0) >> 4;
	uint8_t dac_packet = config_bits | data_upper_nibble;

	// Set DAC CS low
	// start SPI transmit of upper nibble 

	// SPI transmit ends


	// Pack lower nibble of data into upper nibble of packet.
	// Lower 4 bits of this packet are don't cares.
	uint8_t data_lower_nibble = (data & 0x0F) << 4;
	dac_packet = data_lower_nibble;

	// start SPI transmit of lower nibble
	// SPI transmit ends

	// Set DAC CS high
	
}
```
