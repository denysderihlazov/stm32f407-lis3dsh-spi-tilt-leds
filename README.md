\# STM32F407 LIS3DSH SPI Tilt LEDs



Bare Metal Training project for the STM32F407 Discovery board.



The goal of this project is to read tilt information from the onboard LIS3DSH MEMS accelerometer using SPI and show the board direction using the four onboard LEDs.



\## Assignment Goal



The application should:



\* communicate with the onboard MEMS accelerometer using SPI

\* continuously read raw X-axis and Y-axis acceleration data

\* map the raw acceleration values to tilt direction

\* turn on one of four Discovery LEDs depending on board tilt

\* keep all LEDs off when the board is flat

\* use a small dead-zone to avoid LED flickering

\* provide logic analyzer traces for output verification

\* include a video demonstration



\## Hardware



\* \*\*MCU:\*\* STM32F407VGT6

\* \*\*Board:\*\* STM32F407 Discovery

\* \*\*Board revision:\*\* MB997E

\* \*\*Accelerometer:\*\* LIS3DSH onboard MEMS sensor

\* \*\*Interface:\*\* SPI1

\* \*\*Outputs:\*\* onboard Discovery LEDs

\* \*\*Logic analyzer:\*\* Kingst LA2016



\## SPI1 Configuration



The LIS3DSH accelerometer is connected to SPI1.



| STM32 Pin | Function |

| --------- | -------- |

| PA5 | SPI1\_SCK |

| PA6 | SPI1\_MISO |

| PA7 | SPI1\_MOSI |

| PE3 | LIS3DSH\_CS |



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



The SPI configuration uses SPI Mode 3.



\## LED Mapping



The four onboard LEDs are used to show board tilt direction.



| LED | STM32 Pin | Planned Direction |

| --- | --------- | ----------------- |

| GREEN | PD12 | Forward / Top |

| RED | PD14 | Backward / Bottom |

| ORANGE | PD13 | Left |

| BLUE | PD15 | Right |



The final direction mapping may be adjusted after checking the real X/Y axis orientation of the accelerometer.



\## Project Structure



```text

Core/                 STM32 application source code

Drivers/              STM32 HAL and CMSIS drivers

Libs/LIS3DSH/Inc/     LIS3DSH public header

Libs/LIS3DSH/Src/     LIS3DSH driver source

docs/logic\_analyzer/  logic analyzer captures

docs/images/          screenshots

```



\## Planned LIS3DSH Driver API



```c

HAL\_StatusTypeDef LIS3DSH\_Init(SPI\_HandleTypeDef \*hspi);

uint8\_t LIS3DSH\_ReadWhoAmI(void);



HAL\_StatusTypeDef LIS3DSH\_ReadReg(uint8\_t reg, uint8\_t \*value);

HAL\_StatusTypeDef LIS3DSH\_WriteReg(uint8\_t reg, uint8\_t value);



HAL\_StatusTypeDef LIS3DSH\_ReadRaw(int16\_t \*x, int16\_t \*y, int16\_t \*z);

```



\## Planned Control Logic



The application will continuously read X and Y acceleration values.



Expected behavior:



```text

Board tilted forward  -> GREEN LED ON

Board tilted backward -> RED LED ON

Board tilted left     -> ORANGE LED ON

Board tilted right    -> BLUE LED ON

Board flat            -> all LEDs OFF

```



A small dead-zone will be used around the flat position to avoid flickering.



\## Logic Analyzer Verification



The LED output signals will be captured using the Kingst LA2016 logic analyzer.



Planned connection:



| LA Channel | STM32 Pin | Signal |

| ---------- | --------- | ------ |

| CH0 | PD12 | GREEN LED |

| CH1 | PD13 | ORANGE LED |

| CH2 | PD14 | RED LED |

| CH3 | PD15 | BLUE LED |

| GND | GND | Ground |



The trace should show output changes when the board is tilted in different directions.



\## Status



Implemented:



\* new STM32CubeIDE project

\* SPI1 configuration

\* LIS3DSH chip select on PE3

\* onboard LED GPIO outputs on PD12, PD13, PD14 and PD15

\* SPI Mode 3 configuration



TODO:



\* add LIS3DSH driver library

\* read and verify WHO\_AM\_I register

\* configure accelerometer output data rate and scale

\* read raw X/Y/Z acceleration data

\* implement tilt direction logic

\* capture logic analyzer trace

\* record demo video

