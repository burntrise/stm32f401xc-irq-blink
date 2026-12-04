Second milestone. This builds on the TIM2 interrupt blink from the first milestone.

- [ ] Wire a momentary button between PB0 and GND and configure PB0 as an input with a pull-up.
- [ ] Use the main loop to debounce the button and switch modes once per press.
- [ ] Verify 500 ms between LED transitions in slow mode and 200 ms in fast mode.
- [ ] Verify that holding the button does not switch modes again, and that releasing it allows the next press.

Add the firmware after the TIM2 milestone lands.
