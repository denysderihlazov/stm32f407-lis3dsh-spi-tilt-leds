# STM32F407 LIS3DSH SPI Tilt LEDs

Bare Metal Training project for the STM32F407 Discovery board.

The application reads raw X-axis and Y-axis acceleration data from the onboard **LIS3DSH MEMS accelerometer** over **SPI1** and indicates board tilt direction using the four onboard LEDs.

The optional LED brightness control is also implemented using **TIM4 hardware PWM**. The PWM duty cycle changes according to the measured tilt magnitude.

## Hardware

* **MCU:** STM32F407VGT6
* **Board:** STM32F407 Discovery
* **Board revision:** MB997E
* **Accelerometer:** LIS3DSH onboard MEMS sensor
* **Logic analyzer:** Kingst LA2016

## Interfaces

### SPI1 — LIS3DSH

| STM32 Pin | Function |
| --------- | -------- |
| PA5 | SPI1_SCK |
| PA6 | SPI1_MISO |
| PA7 | SPI1_MOSI |
| PE3 | LIS3DSH_CS |

SPI settings:

```text
Mode: Full-Duplex Master
Data size: 8-bit
First bit: MSB first
NSS: Software
CPOL: High
CPHA: 2 Edge
Baud prescaler: 16
```

The SPI configuration uses **SPI Mode 3**.

### TIM4 — Onboard LED PWM

| STM32 Pin | LED | TIM4 Channel |
| --------- | --- | ------------ |
| PD12 | Green | TIM4_CH1 |
| PD13 | Orange | TIM4_CH2 |
| PD14 | Red | TIM4_CH3 |
| PD15 | Blue | TIM4_CH4 |

TIM4 settings:

```text
Prescaler: 15
Period: 999
PWM mode: PWM mode 1
PWM frequency: 1 kHz
```

## LIS3DSH Configuration

The application first reads the `WHO_AM_I` register.

Expected device ID:

```text
Register address: 0x0F
Expected value:   0x3F
```

The accelerometer is configured through `CTRL_REG4`:

```text
CTRL_REG4 = 0x6F
```

Configuration:

```text
ODR: 100 Hz
BDU: enabled
X axis: enabled
Y axis: enabled
Z axis: enabled
```

Raw acceleration registers used by the application:

```text
OUT_X_L = 0x28
OUT_X_H = 0x29
OUT_Y_L = 0x2A
OUT_Y_H = 0x2B
```

## Control Logic

The application continuously reads the raw X-axis and Y-axis values.

A dead-zone is used to keep all LEDs off when the board is approximately flat:

```text
TILT_THRESHOLD = 4000
```

The dominant axis is selected by comparing the absolute X and Y values.

Current direction mapping:

| Accelerometer condition | LED |
| ----------------------- | --- |
| Y > threshold | Orange |
| Y < -threshold | Blue |
| X > threshold | Red |
| X < -threshold | Green |
| X and Y inside dead-zone | All LEDs OFF |

Only one direction LED is active at a time.

## PWM Brightness Control

LED brightness changes according to the tilt magnitude.

The dominant-axis magnitude is mapped from:

```text
4000 ... 16000
```

to the TIM4 compare range:

```text
0 ... 1000
```

Behavior:

```text
small tilt  -> low PWM duty cycle  -> dim LED
medium tilt -> medium duty cycle   -> brighter LED
large tilt  -> high PWM duty cycle -> bright LED
```

Values above `TILT_MAX` are limited to the maximum PWM duty cycle.

## Project Structure

```text
Core/                   STM32 application source code
Drivers/                STM32 HAL and CMSIS drivers
docs/                   KingstVIS logic analyzer captures
Workshop6.ioc           STM32CubeMX configuration
```

## Logic Analyzer Verification

Signals were captured using a **Kingst LA2016** logic analyzer and saved in the native **KingstVIS `.kvdat` format**.

KingstVIS can be downloaded from the official Kingst website:

```text
https://www.qdkingst.com/en/download
```

The saved capture files can be opened in KingstVIS for offline analysis.

### SPI Communication

Logic analyzer connection:

| LA Channel | STM32 Pin | Signal |
| ---------- | --------- | ------ |
| CH0 | PA5 | SPI1_SCK |
| CH1 | PE3 | LIS3DSH_CS |
| CH2 | PA7 | SPI1_MOSI |
| CH3 | PA6 | SPI1_MISO |
| GND | GND | Ground |

KingstVIS SPI analyzer settings:

```text
MOSI: CH2
MISO: CH3
SCLK: CH0
SCS:  CH1

MSB First
8 Bits per Transfer
CPOL = 1
CPHA = 1
Enable line Active Low
```

Observed cyclic read commands include:

```text
0xA8 -> OUT_X_L read
0xA9 -> OUT_X_H read
0xAA -> OUT_Y_L read
0xAB -> OUT_Y_H read
```

The corresponding MISO bytes contain the raw accelerometer output data.

### PWM LED Outputs

Logic analyzer connection:

| LA Channel | STM32 Pin | LED | TIM4 Channel |
| ---------- | --------- | --- | ------------ |
| CH0 | PD12 | Green | TIM4_CH1 |
| CH1 | PD13 | Orange | TIM4_CH2 |
| CH2 | PD14 | Red | TIM4_CH3 |
| CH3 | PD15 | Blue | TIM4_CH4 |
| GND | GND | Ground | - |

The capture shows that:

* different LED channels become active for different board tilt directions
* all LED outputs are inactive inside the dead-zone
* the PWM duty cycle changes according to the tilt magnitude

## Logic Analyzer Files

KingstVIS capture files:

```text
docs/
├── SPI.kvdat
└── led_pwm_tilt_control.kvdat
```

Files:

* `SPI.kvdat` — continuous LIS3DSH X/Y register reads over SPI1
* `led_pwm_tilt_control.kvdat` — TIM4 PWM LED outputs during board tilt

## Status

Implemented:

* LIS3DSH communication over SPI1
* `WHO_AM_I` verification
* LIS3DSH initialization
* continuous raw X/Y acceleration reading
* dead-zone around the flat position
* dominant-axis tilt direction detection
* four-direction onboard LED indication
* TIM4 hardware PWM
* LED brightness control according to tilt magnitude
* SPI logic analyzer capture
* PWM LED logic analyzer capture
* GitHub repository
* demo video

## Demo Video

Video link:

[STM32F407 LIS3DSH SPI Tilt LEDs with PWM Brightness Control](https://www.youtube.com/watch?v=pLOupcSk-8I)

This video demonstrates:

* LIS3DSH acceleration data used for tilt direction detection
* flat position with all LEDs off
* four-direction LED indication
* dead-zone behavior
* LED brightness changing according to tilt magnitude using TIM4 PWM
