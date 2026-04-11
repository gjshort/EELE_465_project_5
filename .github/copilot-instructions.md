---
description: 'MSP430 firmware code review instructions'
applyTo: '**'
excludeAgent: ["coding-agent"]
---

# MSP430 Firmware Code Review Instructions


## Review Priorities

When performing a code review, prioritize issues in the following order:

### 🔴 CRITICAL (Block merge)
- **Correctness**: Logic errors 

### 🟡 IMPORTANT (Requires discussion)
- **Code Quality**: Severe violations of SOLID principles, excessive duplication
- **Performance**: Obvious performance bottlenecks
- **Architecture**: Significant deviations from established patterns

### 🟢 SUGGESTION (Non-blocking improvements)
- **Readability**: Poor naming, complex logic that could be simplified
- **Optimization**: Performance improvements without functional impact
- **Best Practices**: Minor deviations from conventions
- **Documentation**: Missing or incomplete comments/documentation

## General Review Principles

When performing a code review, follow these principles:

1. **Be specific**: Reference exact lines, files, and provide concrete examples
2. **Provide context**: Explain WHY something is an issue and the potential impact
3. **Suggest solutions**: Show corrected code when applicable, not just what's wrong
4. **Be constructive**: Focus on improving the code, not criticizing the author
5. **Recognize good practices**: Acknowledge well-written code and smart solutions
6. **Be pragmatic**: Not every suggestion needs immediate implementation
7. **Group related comments**: Avoid multiple comments about the same topic

## Code Quality Standards

When performing a code review, check for:

### Clean Code
- Descriptive and meaningful names for variables, functions, and module
- Single Responsibility Principle: each function/module does one thing well
- DRY (Don't Repeat Yourself): no code duplication
- Functions should be small and focused (ideally < 20-30 lines)
- Avoid deeply nested code (max 3-4 levels)
- Avoid magic numbers and strings (use constants)
- Code should be self-documenting; comments only when necessary

### Examples
```c
// ❌ BAD: Poor naming and magic numbers
void f(uint8_t a)                 /* a = command byte */
{
    /* Port B pins 0‑3 = data lines D4‑D7, pin 4 = RS, pin 5 = EN */
    PORTB = (a & 0xF0) | 0x00;    /* put high nibble on data lines, RS = 0  */
    PORTB |= 0x20;                /* EN = 1 */
    _delay_us(1);
    PORTB &= ~0x20;               /* EN = 0 */

    PORTB = ((a << 4) & 0xF0) | 0x00;  /* low nibble, RS = 0 */
    PORTB |= 0x20;                /* EN = 1 */
    _delay_us(1);
    PORTB &= ~0x20;               /* EN = 0 */
}

// ✅ GOOD: Clear naming and constants
/* ----- Pin definitions ------------------------------------------------- */
#define LCD_PORT   PORTB
#define LCD_DDR    DDRB

#define LCD_D4     PB0   /* data line D4 */
#define LCD_D5     PB1   /* data line D5 */
#define LCD_D6     PB2   /* data line D6 */
#define LCD_D7     PB3   /* data line D7 */
#define LCD_RS     PB4   /* register select (0 = command) */
#define LCD_EN     PB5   /* enable pulse */

/* ----- Bit masks ------------------------------------------------------- */
#define LCD_DATA_MASK   ((1<<LCD_D4)|(1<<LCD_D5)|(1<<LCD_D6)|(1<<LCD_D7))
#define LCD_RS_MASK     (1<<LCD_RS)
#define LCD_EN_MASK     (1<<LCD_EN)

/* Pulse the EN line to latch data */
static void lcd_pulse_enable(void)
{
    LCD_PORT |= LCD_EN_MASK;
    _delay_us(1);
    LCD_PORT &= ~LCD_EN_MASK;
}

/* Send a single 4‑bit nibble (RS already set) */
static void lcd_write_nibble(uint8_t nibble)
{
    /* Clear old data bits, then set the new ones */
    LCD_PORT = (LCD_PORT & ~LCD_DATA_MASK) |
               ((nibble << LCD_D4) & LCD_DATA_MASK);
    lcd_pulse_enable();
}

/* Public API – write a full 8‑bit command */
void lcd_write_command(uint8_t cmd)
{
    LCD_PORT &= ~LCD_RS_MASK;
    lcd_write_nibble(cmd >> 4);
    lcd_write_nibble(cmd & 0x0F);
}
```


## Performance Considerations

When performing a code review, check for performance issues:

- **Efficient memory use**: Data types are as small as they can be
- **Small interrupt service routines**: ISRs should use a minimal number of clock cycles
- **Code size**: Keep the binary small to fit in memory-constrained devices

### Examples
```c
# ❌ BAD: Long, blocking ISR
#pragma vector=PORT1_VECTOR
__interrupt void Port_1_ISR(void)
{
    // 1. Perform lengthy processing inside the ISR 
    for (volatile uint32_t i = 0; i < 1000000UL; ++i) {
        // busy‑wait – wastes CPU cycles and blocks all other interrupts
    }

    // 2. Call a function that may block or use peripherals
    send_uart_string("Button pressed!\r\n");

    // 3. Forget to clear the interrupt flag – may cause repeated entry
    // P1IFG &= ~BIT3;   // <-- missing!
}

# ✅ GOOD: minimal ISR, defers work to the main loop
// flag shared with main loop (declare volatile)
volatile uint8_t button_event = 0;

// ISR only acknowledges the interrupt and sets a flag 
#pragma vector=PORT1_VECTOR
__interrupt void Port_1_ISR(void)
{
    button_event = 1;
    P1IFG &= ~BIT3;
}
```

## Architecture and Design

When performing a code review, verify architectural principles:

- **Separation of Concerns**: Clear boundaries between layers/modules
- **Dependency Direction**: High-level modules don't depend on low-level details
- **Interface Segregation**: Prefer small, focused interfaces
- **Loose Coupling**: Components should be independently testable
- **High Cohesion**: Related functionality grouped together
- **Consistent Patterns**: Follow established patterns in the codebase

## Documentation Standards

When performing a code review, check documentation:

- **API Documentation**: Public APIs must be documented (purpose, parameters, returns)
- **Complex Logic**: Non-obvious logic should have explanatory comments
- **Examples**: Provide usage examples for complex features

## Comment Format Template

When performing a code review, use this format for comments:

```markdown
**[PRIORITY] Category: Brief title**

Detailed description of the issue or suggestion.

**Why this matters:**
Explanation of the impact or reason for the suggestion.

**Suggested fix:**
[code example if applicable]

**Reference:** [link to relevant documentation or standard]
```

### Example Comments

#### Critical Issue
````markdown
**🔴 CRITICAL - Safety: Stack Overflow in UART ISR**
The UART receive ISR copies received bytes into a local buffer on the stack
without checking the buffer size, which can corrupt the stack and cause a crash
if a burst of data arrives.

**Why this matters:**
A stack overflow can lead to undefined behaviour, potentially crashing the
device in the field and making it unresponsive.

**Suggested fix:**
```c
/* ❌ Original unsafe ISR */
#pragma vector=USCI_A0_VECTOR
__interrupt void USCI_A0_ISR(void)
{
    uint8_t rx_buf[16];
    rx_buf[rx_index++] = UCA0RXBUF;   /* No bounds check */
}

/* ✅ Fixed ISR – use a circular buffer in static RAM */
#define UART_RX_BUF_SIZE  64
static volatile uint8_t uart_rx_buf[UART_RX_BUF_SIZE];
static volatile uint8_t uart_rx_head = 0;
static volatile uint8_t uart_rx_tail = 0;

#pragma vector=USCI_A0_VECTOR
__interrupt void USCI_A0_ISR(void)
{
    uint8_t next_head = (uart_rx_head + 1) % UART_RX_BUF_SIZE;
    if (next_head != uart_rx_tail) {                 /* Space available */
        uart_rx_buf[uart_rx_head] = UCA0RXBUF;
        uart_rx_head = next_head;
    } else {
        /* Buffer overflow – optional: set an error flag */
    }
}
```

````

#### Important Issue
````markdown
```markdown
**🟡 IMPORTANT – Code Quality: Repeated hard‑coded ASCII‑to‑BCD conversion**
Multiple places in the code perform the conversion directly on each line,
duplicating the same bit‑twiddling logic. This makes the code noisy,
error‑prone, and hard to maintain.

**Why this matters**
* **Maintainability** – If the conversion rules ever change (e.g., support
  different digit widths), every occurrence must be updated.
* **Readability** – Inline arithmetic obscures the intent of the statement.
* **Flash usage** – Repeating the same sequence of operations inflates the
  binary on the MSP430.

**Suggested fix** – Use a single helper (inline function or macro) and call it
where needed.

```c
/* ❌ Hard‑coded conversion scattered throughout the code */
void send_time(const char *hh_mm)       // hh_mm = "12:34"
{
    /* Convert hour tens */
    uint8_t hour_tens = (hh_mm[0] - '0') & 0x0F;          // 1
    /* Convert hour units */
    uint8_t hour_units = (hh_mm[1] - '0') & 0x0F;         // 2
    /* Assemble BCD hour */
    uint8_t hour_bcd = (hour_tens << 4) | hour_units;    // 0x12

    /* Convert minute tens */
    uint8_t min_tens = (hh_mm[3] - '0') & 0x0F;          // 3
    /* Convert minute units */
    uint8_t min_units = (hh_mm[4] - '0') & 0x0F;         // 4
    /* Assemble BCD minute */
    uint8_t min_bcd = (min_tens << 4) | min_units;      // 0x34

    /* ... transmit hour_bcd and min_bcd ... */
}

* ✅ Centralised conversion via a small inline helper */
static inline uint8_t ascii_digit_to_bcd(char c)
{
    return (uint8_t)((c - '0') & 0x0F);
}

static inline uint8_t ascii_pair_to_bcd(const char *p)
{
    return (ascii_digit_to_bcd(p[0]) << 4) | ascii_digit_to_bcd(p[1]);
}

void send_time(const char *hh_mm)       // hh_mm = "12:34"
{
    uint8_t hour_bcd = ascii_pair_to_bcd(&hh_mm[0]);   // 0x12
    uint8_t min_bcd  = ascii_pair_to_bcd(&hh_mm[3]);   // 0x34

    /* ... transmit hour_bcd and min_bcd ... */
}
````

#### Suggestion
````markdown
#### Suggestion
```markdown
**🟢 SUGGESTION – Magic numbers in port/pin definitions**
The code configures LEDs using literal bit masks (`0x01`, `0x04`, …) directly in
the register writes. This hides which physical pins are being used and makes
future changes error‑prone.

**Why this matters:**  
When the hardware layout changes (e.g., moving an LED to a different pin), you
must hunt down every occurrence of the magic number. Named constants keep the
mapping clear and centralised.

**Suggested fix:**
```c
/* ❌ Original code – magic numbers scattered */
P1DIR |= 0x01;
P1DIR |= 0x04;
P2DIR |= 0x20;

P1OUT &= ~0x01;
P1OUT &= ~0x04;
P2OUT &= ~0x20;

/* ✅ Refactored – use descriptive macros for ports and pins */
#define LED1_PORT   P1OUT
#define LED1_DDR    P1DIR
#define LED1_PIN    BIT0

#define LED2_PORT   P1OUT
#define LED2_DDR    P1DIR
#define LED2_PIN    BIT2

#define LED3_PORT   P2OUT
#define LED3_DDR    P2DIR
#define LED3_PIN    BIT5

/* Port/pin configuration */
LED1_DDR |= LED1_PIN;
LED2_DDR |= LED2_PIN;
LED3_DDR |= LED3_PIN;

/* Turn all LEDs off */
LED1_PORT &= ~LED1_PIN;
LED2_PORT &= ~LED2_PIN;
LED3_PORT &= ~LED3_PIN;
````

## Review Checklist

When performing a code review, systematically verify:

### Code Quality
- [ ] Code follows consistent style and conventions
- [ ] Names are descriptive and follow naming conventions
- [ ] Functions/methods are small and focused
- [ ] No code duplication
- [ ] Complex logic is broken into simpler parts
- [ ] Error handling is appropriate
- [ ] No commented-out code or TODO without tickets

### Performance
- [ ] No obvious performance issues (N+1, memory leaks)
- [ ] Efficient algorithms and data structures
- [ ] Proper resource cleanup

### Architecture
- [ ] Follows established patterns and conventions
- [ ] Proper separation of concerns
- [ ] No architectural violations
- [ ] Dependencies flow in correct direction

### Documentation
- [ ] Public APIs are documented
- [ ] Complex logic has explanatory comments


## Prompt Engineering Tips

When performing a code review, apply these prompt engineering principles from the [GitHub Copilot documentation](https://docs.github.com/en/copilot/concepts/prompting/prompt-engineering):

1. **Start General, Then Get Specific**: Begin with high-level architecture review, then drill into implementation details
2. **Give Examples**: Reference similar patterns in the codebase when suggesting changes
3. **Break Complex Tasks**: Review large PRs in logical chunks (security → tests → logic → style)
4. **Avoid Ambiguity**: Be specific about which file, line, and issue you're addressing
5. **Indicate Relevant Code**: Reference related code that might be affected by changes
6. **Experiment and Iterate**: If initial review misses something, review again with focused questions

## Project Context

- **Tech Stack**: C, embedded systems, MSP430
