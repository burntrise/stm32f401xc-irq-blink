# STM32 TIM2 interrupt blink

Learning project for the STM32F401CC Black Pill. TIM2 will raise an interrupt every 100 ms. Its handler will count the ticks and toggle the onboard active-low LED on PC13.

## First milestone

Use only the board and its onboard LED. Toggle the LED after five timer interrupts for 500 ms on and 500 ms off. Check that one interrupt counts as one tick.

## Second milestone

Connect a momentary push button to PB0 and let the main loop use it to select the blink speed.

| Mode | Time between LED transitions |
| --- | ---: |
| Slow | 500 ms |
| Fast | 200 ms |

One press should select the other mode. Add debouncing and check that holding the button does not switch modes repeatedly.

This repository starts with the project plan. Firmware will be added as each milestone is implemented.
