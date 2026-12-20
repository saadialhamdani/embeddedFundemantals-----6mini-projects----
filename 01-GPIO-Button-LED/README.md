# Project 1 — GPIO button and LED

- Read the blue B1 button on PC13 and pulse the green LD2 LED on PA5.
- Use the onboard button and LED. No jumper wires are needed.

## How it works

- `clockset()` enables GPIOA and GPIOC through `RCC_AHB1ENR`.
- `main()` sets PA5 to output mode and PC13 to input mode.
- `bottonclickLED()` polls bit 13 of `GPIOC_IDR`. When the bit is high, it sets bit 5 of `GPIOA_ODR`, waits, then clears the bit.
- The code waits for PC13 to go low before it can trigger another pulse. A short delay helps filter mechanical switch bounce.
- `delay()` counts loop iterations. The pulse length depends on the CPU clock and compiler settings.

## Button polarity

- The current code triggers on a high input. On an active-low B1 button, that means the LED can flash at startup and again when you release the button.
- For a pulse on press with active-low wiring, use `(GPIOC_IDR & (1U << 13)) == 0U` as the condition in both the `if` and the wait loop.
- The wait loop blocks other work in `main()` until the input changes.

## Build and upload

- Connect the NUCLEO-F401RE through its ST-LINK USB port.
- Open a PlatformIO terminal in the repository root, beside `platformio.ini`.
- Run `pio run -e project1 -t upload` to build and flash the C++ firmware.

## Test checklist

- [ ] Watch LD2 when the board resets.
- [ ] Press and hold B1, then release it. Check which transition triggers the pulse.
- [ ] Repeat several times and check for one pulse per button cycle.
