# STM32F103C8T6 - Dual Potentiometer, LCD \& UART

A simple STM32F103C8T6 Blue Pill project using HAL. In this project, two potentiometers are read using the STM32 ADC and their values are displayed on a 16x4 LM041L LCD and on a UART terminal.

The LCD contrast can also be adjusted through a UART command. Instead of using a physical potentiometer for the LCD contrast, PWM is generated from the STM32 and passed through an RC low-pass filter to produce a variable DC voltage for the LCD V0 pin.

## Features

* STM32F103C8T6 Blue Pill
* Two ADC inputs for potentiometers
* 16x4 LM041L LCD in 4-bit mode
* UART terminal for monitoring ADC values
* UART command for LCD contrast adjustment
* PWM + RC filter for digital LCD contrast control
* LCD driver written using `lcd.c` and `lcd.h`
* STM32 HAL

## Hardware

* STM32F103C8T6 Blue Pill
* LM041L 16x4 LCD
* 2x potentiometers
* USB-to-TTL converter
* Resistor and capacitor for PWM RC filter

## LCD Contrast Circuit

The PWM output is filtered using an RC low-pass filter:

```text
STM32 PWM
    |
    R
    |
    +-------> LCD V0
    |
    C
    |
   GND
```

The PWM duty cycle controls the average voltage applied to the LCD contrast pin.

Example:

```text
0%   -> 0V
25%  -> \\\~0.83V
50%  -> \\\~1.65V
75%  -> \\\~2.48V
100% -> \\\~3.3V
```

The actual contrast range depends on the LCD.

## Project Structure

```text
Core/
├── Inc/
│   ├── main.h
│   └── lcd.h
│
└── Src/
    ├── main.c
    └── lcd.c
```

`lcd.c` and `lcd.h` contain the LCD driver, while `main.c` handles ADC, UART, PWM and the main application.

## ADC

The STM32F103C8T6 has a 12-bit ADC, giving values from `0` to `4095`.

Voltage is calculated using:

```c
Voltage = (ADC\\\_Value \\\* 3.3) / 4095;
```

The two potentiometer values are continuously updated on the LCD and UART terminal.

## UART

UART is used to:

* Display the potentiometer readings
* Display calculated voltages
* Receive commands
* Adjust LCD contrast

Example output:

```text
POT1: 2048
POT2: 3150
```

## Tools Used

* STM32CubeIDE
* STM32CubeMX
* STM32 HAL
* STM32F103C8T6
* LM041L 16x4 LCD

## Author

M. Jawad Haider

Electronics Engineering Technology  
Embedded Systems | STM32 | C/C++ | PCB Design



