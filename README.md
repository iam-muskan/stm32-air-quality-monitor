# STM32 Air Quality Monitor

Measures temperature, humidity, gas and dust and raises an alert when a reading passes a safety threshold. The firmware targets an STM32F103C8T6 (Blue Pill). The Python files are separate simulation and test programs that run on a computer without the board.

## Files

- `main.c` - STM32 HAL firmware. Pins in its header: DHT22 on PA1, MQ-135 on PA0, MQ-7 on PA2, GP2Y1010 dust sensor on PA4 (LED on PA3), SSD1306 OLED on PB6 and PB7, buzzer on PA8, LEDs on PA9 and PA10.
- `final_code.ino` - Arduino-IDE version for the same board, with a DHT22, an MQ-135, a GP2Y1010 dust sensor and a 16x2 LCD. Serial output at 115200 baud.
- `sketch_oct25a.ino` - small test sketch for the DHT22 and an SSD1306 OLED. The `.bin`, `.elf`, `.hex` and `.map` files with the same name are its compiled output.
- `pythonmpp.py` - Python simulation of sensor readings and control logic.
- `codestruc2.py` - Python console program: type in sensor values and it shows them and triggers an alert past the thresholds.
- `main.c.xlsx` - an export from ST's MCU selector listing STM32F102C8T6 and STM32F102C8T6TR with package, flash, RAM and price. It is not a copy of `main.c`, despite what this README said until 20 December 2026.

## What is original and what was reconstructed

`main.c` and `final_code.ino` were committed truncated. `main.c` ended mid-line inside `MX_I2C1_Init`; `final_code.ino` ended mid-statement in `loop()`. Both were repaired on 20 December 2026 so that the repository holds code that could be built. Each file now carries a note at the top saying exactly what is hers and what was rebuilt:

- **Original**: the clock setup, ADC1 with DMA, the sensor conversion functions, the threshold and alert logic, the buzzer and LED handling, the microsecond delay on TIM1, and in the Arduino file everything up to the MQ-135 read.
- **Rebuilt**: the end of `MX_I2C1_Init` and the missing `MX_GPIO_Init`, `MX_DMA_Init`, `MX_TIM1_Init` and `Error_Handler`; the DHT22 read in `main.c`, which was a placeholder returning invented values; and the rest of `loop()` in `final_code.ino`.
- **Restored**: the OLED calls, which were commented out and are now called again. The SSD1306 driver they call is still not in this repository; add `ssd1306.c` and `ssd1306.h` to the project before building.

Neither file has been compiled against the STM32 HAL or run on hardware since the repair. The working version that ran on the real board was written in the Arduino IDE and is not in this repository.

## Notes

- `main.c` and `final_code.ino` are different versions with different sensor sets: `main.c` has the MQ-7, `final_code.ino` does not. They also use different pins for the dust sensor.
- In `final_code.ino`, PA2 is defined twice, once as the dust sensor input and once as the LCD RS line. It compiles, but the two cannot share a pin.
- In `main.c`, the dust reading is taken from a continuously running DMA conversion, so the sample is not synchronised to the LED pulse. There is a comment on the function saying what to change.
- The build output of the test sketch (`.bin`, `.elf`, `.hex`, `.map`, about 1.2 MB) is left in place; it belongs in a build folder or in `.gitignore`.
