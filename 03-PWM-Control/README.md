# Project 3 — PWM generation and input capture

- Generate a pulse-width modulated signal on PA5 using TIM2 channel 1.
- Feed the signal back into PA6 so TIM3 can measure its frequency and duty cycle.
- The current [main.cpp](src/main.cpp) uses `timer2_pwm_init(2, 50)` for a visible blink. Use the 1 kHz test below to check measurements.

## Wiring

- For the onboard LED test, connect only the USB cable.
- For input capture, unplug USB, connect D13 (PA5) to D12 (PA6) with one jumper, then reconnect USB. The pins share ground on the same board.
- For an optional external LED, place D13, D12 and one end of a 330 Ω resistor in the same connected breadboard row. Connect the other resistor lead to the LED's long leg and the short leg to GND. Leave the 3.3 V pin unused.

## How it works

- `gpio_pwm_clock_init()` routes TIM2 to PA5 through alternate function 1.
- `timer2_pwm_init()` sets the period with ARR and the high time with CCR1. At a 16 MHz timer clock, a prescaler of 15 gives one tick per microsecond.
- `pwm_start()` and `pwm_stop()` control the output. Use `set_pwm_duty()` to change brightness and `set_pwm_frequency()` to change the repetition rate.
- `input_capture_init()` connects PA6 to TIM3 through alternate function 2. Each rising edge captures the period and restarts the counter. The falling edge captures the high time.
- `pwm_measure_period_and_duty()` returns 1 for a valid sample and updates both output variables. It skips the first partial cycle and rejects overflow or missed captures.
- Frequency in Hz is `1,000,000 / period_ticks`. Duty in percent is `100 × high_ticks / period_ticks`.

## Build and upload

- Connect the NUCLEO-F401RE through its ST-LINK USB port.
- Open a PlatformIO terminal in the repository root, beside `platformio.ini`.
- Run `pio run -e project3 -t upload` to build and flash the C++ firmware.

## Test checklist

- [ ] Upload the current 2 Hz configuration. Expect LD2 to turn on for 250 ms and off for 250 ms.
- [ ] Connect D13 to D12. Change the initialization to `timer2_pwm_init(1000, 50)` and upload again.
- [ ] Use a debug build and inspect `frequency` and `duty_cycle` after a successful measurement. Expect about 1,000 Hz and 50% from 1,000 period ticks and 500 high ticks.
- [ ] Try `timer2_pwm_init(500, 25)`. Expect 2,000 period ticks and 500 high ticks. The high time stays the same while the period doubles.

## Measurement limits

- At one tick per microsecond, the 16-bit TIM3 counter wraps after 65.536 ms. The 2 Hz signal takes 500 ms per cycle, so the LED can blink correctly while capture fails.
- Keep polling without delays. A steady 0% or 100% output lacks the edges needed to measure a complete cycle.
- The program does not print measurements to the serial terminal.
