CROSS_COMPILE ?= arm-none-eabi-
CMSIS_DEVICE ?= deps/cmsis-device-f4
CMSIS_CORE ?= deps/CMSIS_5
BUILD_DIR ?= build

STARTUP := $(CMSIS_DEVICE)/Source/Templates/gcc/startup_stm32f401xc.s
SYSTEM := $(CMSIS_DEVICE)/Source/Templates/system_stm32f4xx.c
SOURCES := irq_blink.c init_hook.c $(STARTUP) $(SYSTEM)
HEADERS := $(wildcard $(CMSIS_DEVICE)/Include/*.h $(CMSIS_CORE)/CMSIS/Core/Include/*.h)

ARCH_FLAGS := -mcpu=cortex-m4 -mthumb
CFLAGS := -std=gnu11 -Os -Wall -Wextra -Werror -ffreestanding -ffunction-sections -fdata-sections
CPPFLAGS := -DSTM32F401xC -I"$(CMSIS_DEVICE)/Include" -I"$(CMSIS_CORE)/CMSIS/Core/Include"
LDFLAGS := -nostdlib -Wl,--gc-sections -Tflash.ld

.PHONY: all
all: $(BUILD_DIR)/irq_blink.bin

$(BUILD_DIR)/irq_blink.elf: $(SOURCES) $(HEADERS) flash.ld Makefile
	mkdir -p "$(@D)"
	$(CROSS_COMPILE)gcc $(ARCH_FLAGS) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) $(SOURCES) -o "$@"

$(BUILD_DIR)/irq_blink.bin: $(BUILD_DIR)/irq_blink.elf
	$(CROSS_COMPILE)objcopy -O binary "$<" "$@"
