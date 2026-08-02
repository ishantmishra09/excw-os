CC      := gcc
LD      := ld
AS      := nasm
GRUB    := grub2-mkrescue
QEMU    := qemu-system-x86_64

BOOT_DIR    := boot
KERNEL_DIR  := kernel
DRIVER_DIR  := drivers
LIB_DIR     := libc
ISO_DIR     := iso
BUILD_DIR   := build

KERNEL_BIN  := $(BUILD_DIR)/kernel.bin
ISO_IMAGE   := excw.iso

CFLAGS := -m32 -ffreestanding -fno-stack-protector -fno-pic -nostdlib \
          -Wall -Wextra \
          -I$(BOOT_DIR) -I$(KERNEL_DIR) -I$(LIB_DIR) -I$(DRIVER_DIR) \
          -MMD -MP

NASMFLAGS := -f elf32 -I$(KERNEL_DIR)/
LDFLAGS   := -m elf_i386 -T $(BOOT_DIR)/linker.ld

SRC_DIRS := $(BOOT_DIR) $(KERNEL_DIR) $(DRIVER_DIR) $(LIB_DIR)
C_SRCS   := $(shell find $(SRC_DIRS) -name '*.c')
ASM_SRCS := $(shell find $(SRC_DIRS) -name '*.asm')

C_OBJS   := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SRCS))
ASM_OBJS := $(patsubst %.asm,$(BUILD_DIR)/%.o,$(ASM_SRCS))
OBJS     := $(ASM_OBJS) $(C_OBJS)
DEPS     := $(C_OBJS:.o=.d)

# --- Build ---
all: $(ISO_IMAGE)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.asm
	@mkdir -p $(dir $@)
	$(AS) $(NASMFLAGS) $< -o $@

$(KERNEL_BIN): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(ISO_IMAGE): $(KERNEL_BIN)
	cp $(KERNEL_BIN) $(ISO_DIR)/boot/
	$(GRUB) -o $@ $(ISO_DIR)

run: $(ISO_IMAGE)
	$(QEMU) -cdrom $(ISO_IMAGE)

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ISO_IMAGE)
	rm -f $(ISO_DIR)/boot/kernel.bin

-include $(DEPS)

.PHONY: all run clean