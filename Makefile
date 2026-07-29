CC 		:= gcc
LD 		:= ld
AS 		:= nasm
GRUB 	:= grub2-mkrescue
QEMU 	:= qemu-system-x86_64

# Directories

BOOT_DIR 	:= boot
KERNEL_DIR 	:= kernel
ISO_DIR 	:= iso
BUILD_DIR	:= build

# Output

KERNEL_BIN	:= $(BUILD_DIR)/kernel.bin
ISO_IMAGE	:= excw.iso

# Flags

CFLAGS := \
	-m32 \
	-ffreestanding \
	-fno-stack-protector \
	-fno-pic \
	-nostdlib \
	-Wall \
	-Wextra \
	-I$(BOOT_DIR) \
	-I$(KERNEL_DIR)

NASMFLAGS := \
	-f elf32 \
	-I$(KERNEL_DIR)/

LDFLAGS := \
	-m elf_i386 \
	-T $(BOOT_DIR)/linker.ld

# Sources

C_SRCS := \
	$(KERNEL_DIR)/kmain.c

ASM_SRCS := \
	$(BOOT_DIR)/boot.asm

# Objects

C_OBJS 		:= $(patsubst $(KERNEL_DIR)/%.c,$(BUILD_DIR)/kernel/%.o,$(C_SRCS))
ASM_OBJS	:= $(patsubst $(BOOT_DIR)/%.asm,$(BUILD_DIR)/boot/%.o,$(ASM_SRCS))

OBJS		:= $(ASM_OBJS) $(C_OBJS)

# Build

all: $(ISO_IMAGE)

$(BUILD_DIR)/kernel/%.o: $(KERNEL_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/boot/%.o: $(BOOT_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(NASMFLAGS) $< -o $@

$(KERNEL_BIN): $(OBJS)
	mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(ISO_IMAGE): $(KERNEL_BIN)
	cp $(KERNEL_BIN) $(ISO_DIR)/boot/
	$(GRUB) -o $@ $(ISO_DIR)

# Run

run: $(ISO_IMAGE)
	$(QEMU) -cdrom $(ISO_IMAGE)

# Clean

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ISO_IMAGE)
	rm -f $(ISO_DIR)/boot/$(KERNEL_BIN)

.PHONY: all run clean
