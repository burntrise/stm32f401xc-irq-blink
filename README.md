# STM32 TIM2 interrupt blink

Learning project for the STM32F401CC Black Pill. TIM2 raises an interrupt every 100 ms. Its handler counts the ticks and toggles the onboard active-low LED on PC13.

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

Release BOOT0 and reset the board. The expected behavior is 500 ms on and
500 ms off. The build is verified. Board verification is tracked in issue #3.
