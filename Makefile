CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
LD = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy

CFLAGS = -mcpu=cortex-m3 -mthumb -O0 -g -Wall -Icore -Iarch -Iapp
LDFLAGS = -T arch/linker.ld -nostartfiles -Wl,-Map=build/rtos.map

BUILD_DIR = build

SRC_C = core/rtos.c arch/startup.c app/main.c app/tasks.c drivers/uart.c
SRC_S = arch/context_switch.s

OBJ = $(SRC_C:%.c=$(BUILD_DIR)/%.o) $(SRC_S:%.s=$(BUILD_DIR)/%.o)

all: $(BUILD_DIR) $(BUILD_DIR)/rtos.elf $(BUILD_DIR)/rtos.bin

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)/core $(BUILD_DIR)/arch $(BUILD_DIR)/app $(BUILD_DIR)/drivers

$(BUILD_DIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/rtos.elf: $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_DIR)/rtos.bin: $(BUILD_DIR)/rtos.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
