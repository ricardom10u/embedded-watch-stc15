# embedded-watch-stc15

Embedded firmware project for STC15 (8051-family) MCU, written in C.

## Features
- Event-driven state-machine UI on 7-seg display
- UART communication for telemetry/debug
- Peripheral drivers (e.g., DS1302 RTC, EEPROM, ADC, buzzer/music)

## Build
Open `clock/STC_Demo.uvproj` in Keil uVision and build. Flash using STC-ISP.

## Notes
Some low-level BSP / starter code may be provided by instructor/vendor and is not redistributed here.
