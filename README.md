# STM32 TIM2 interrupt blink

Learning project for the STM32F401CC Black Pill.

The current firmware tests a momentary button connected between PB0 and GND.
PB0 uses the internal pull-up. A transition from released to pressed toggles
the onboard active-low LED on PC13. The TIM2 interrupt is disabled during
this test. Mechanical bounce can cause extra toggles.

## First milestone

Use only the board and its onboard LED. Toggle the LED after five timer interrupts for 500 ms on and 500 ms off. Check that one interrupt counts as one tick.

## Second milestone

Connect a momentary push button to PB0 and let the main loop use it to select the blink speed.

| Mode | Time between LED transitions |
| --- | ---: |
| Slow | 500 ms |
| Fast | 200 ms |

One press should select the other mode. Add debouncing and check that holding the button does not switch modes repeatedly.

## Build and flash

Install GNU Make, Git, the Arm GNU toolchain (`arm-none-eabi-gcc` and
`arm-none-eabi-objcopy`), and `dfu-util`. From the repository directory, download
the CMSIS versions used for this project and build:

```sh
mkdir -p deps
git clone --depth 1 --branch v2.6.12 https://github.com/STMicroelectronics/cmsis-device-f4.git deps/cmsis-device-f4
git clone --depth 1 --branch 5.9.0 https://github.com/ARM-software/CMSIS_5.git deps/CMSIS_5
make
```

With the Black Pill in USB DFU mode, write the generated binary to internal flash:

```sh
sudo dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D build/irq_blink.bin
```

Release BOOT0 and reset the board. Press the PB0 button to toggle the LED,
then release it before pressing again. The build is verified. Board testing
and the remaining debounce and speed-control work are tracked in issue #3.
