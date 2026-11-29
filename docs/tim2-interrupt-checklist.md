First milestone for the STM32F401CC Black Pill.

- [ ] Configure TIM2 to generate an update interrupt every 100 ms and enable its IRQ in the NVIC.
- [ ] Acknowledge the timer update flag in the handler and count one tick per interrupt.
- [ ] Toggle the onboard active-low LED on PC13 every five ticks.
- [ ] Verify on the board that the LED stays on for 500 ms and off for 500 ms.

Add the firmware to this branch during the lesson.
