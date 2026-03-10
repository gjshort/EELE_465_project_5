# LCD UI Plan

## LCD Screen UI Format

![lcd_ui](../assets/lcd_ui_format.png)

## lcd_sys_status UI

### Field Offset Addresses

```c
static const uint PATTERN_OFFSET;
static const uint PERIOD_OFFSET;
static const uint TEMPERATURE_OFFSET;
static const uint WINDOW_OFFSET;
static const uint TIME_DATE_OFFSET;
```

### Field Widths
```c
static const uint8_t PATTERN_FIELD_WIDTH = 12;
static const uint8_t PERIOD_FIELD_WIDTH = 15;
static const uint8_t TEMP_FIELD_WIDTH = 7;
static const uint8_t WINDOW_FIELD_WIDTH = 6;
static const uint8_t TIME_DATE_FIELD_WIDTH = 17;
```

### Hardcoded UI Formatting

```c
static const char* period_str = "Period = ";
static const char* seconds_str = " s";
static const char* degrees_str = " ^C";
static const char* window_num_str = "N = ";
```

### Preset Messages
```c
static const char patterns_names[][] = {"Toggle", "Up Counter", "In and Out", "Down counter", "Rotate Left", "Fill Right"}
```

### Functions

```c
write_pattern(pattern_num)
{
	// Go to PATTERN OFFSET
	// Write string according to pattern_num
}
```

```c
write_period(period)
{
	// go to PERIOD_OFFSET
	// write period_str
	// write period
	// write seconds_str
}
```

```c
write_temp(temp)
{
	// go to TEMPERATURE_OFFSET
	// write temp
	// write degrees_str
}
```

```c
write_window_size(window_size)
{
	// go to WINDOW_OFFSET
	// write window_num_str
	// write window_size
}
```

```
write_time_date(time_date)
{
	// go to TIME_DATE_OFFSET
	// write time_date
}
```
