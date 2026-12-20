# Project 2 — TIM2 interrupts and LED blinking

- Blink the green LD2 LED on PA5 automatically using a hardware timer.
- Use the onboard LED. No jumper wires or button presses are required.

## How it works

- `clockset()` and `gpio_init()` enable the peripheral clocks and configure PA5 as an output.
- `TIM2_init()` sets the prescaler and period, loads the settings, clears the initial update flag and enables update interrupts.
- `NVIC_init()` enables TIM2 interrupt number 28 in the processor's interrupt controller.
- `TIM2_start()` starts the counter.
- `TIM2_IRQHandler()` clears the timer's update flag and sets the shared `volatile bool timer2_flag`.
- The main loop clears the software flag and toggles PA5 with XOR. It can do other work between interrupts.

## Why the LED blinks once per second

- With a 16 MHz TIM2 clock, `PSC = 15999` gives 1,000 ticks per second.
- `ARR = 499` makes TIM2 count from 0 through 499. Each interrupt takes 500 ticks, or 0.5 seconds.
- One interrupt turns LD2 on and the next turns it off. A full blink takes 1 second.
- A Boolean flag records only one pending event. If the main loop takes too long, it can miss toggles.

## Build and upload

- Connect the NUCLEO-F401RE through its ST-LINK USB port.
- Open a PlatformIO terminal in the repository root, beside `platformio.ini`.
- Run `pio run -e project2 -t upload` to build and flash the C++ firmware.

## Test checklist

- [ ] Reset the board and check that LD2 starts blinking automatically.
- [ ] Count about 10 complete blinks in 10 seconds.
- [ ] Change `TIM2_ARR` to `250U - 1U` and upload again. Expect about two complete blinks per second.
