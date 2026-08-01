CC 		:= gcc
LD 		:= ld
AS 		:= nasm
GRUB 	:= grub2-mkrescue
QEMU 	:= qemu-system-x86_64

# Directories

BOOT_DIR 	:= boot
KERNEL_DIR 	:= kernel
DRIVER_DIR	:= drivers
LIB_DIR		:= libc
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
	-I$(KERNEL_DIR) \
	-I$(LIB_DIR) \
	-I$(DRIVER_DIR) \

NASMFLAGS := \
	-f elf32 \
	-I$(KERNEL_DIR)/

LDFLAGS := \
	-m elf_i386 \
	-T $(BOOT_DIR)/linker.ld

# Sources

C_SRCS := \
	$(KERNEL_DIR)/kmain.c \
	$(KERNEL_DIR)/gdt/gdt.c \
	$(KERNEL_DIR)/log/logger.c \
	$(KERNEL_DIR)/idt/idt.c \
	$(KERNEL_DIR)/isr/isr.c \
	$(DRIVER_DIR)/terminal.c \
	$(LIB_DIR)/string.c \
	$(LIB_DIR)/kprintf.c \

BOOT_ASM_SRCS := \
    $(BOOT_DIR)/boot.asm

KERNEL_ASM_SRCS := \
    $(KERNEL_DIR)/gdt/e_gdt.asm \
    $(KERNEL_DIR)/idt/e_idt.asm \
    $(KERNEL_DIR)/isr/e_isr.asm


# Objects

KERNEL_OBJS 	:= $(patsubst $(KERNEL_DIR)/%.c,$(BUILD_DIR)/kernel/%.o,$(filter $(KERNEL_DIR)/%.c,$(C_SRCS)))
LIB_OBJS 		:= $(patsubst $(LIB_DIR)/%.c,$(BUILD_DIR)/libc/%.o,$(filter $(LIB_DIR)/%.c,$(C_SRCS)))
DRIVER_OBJS 	:= $(patsubst $(DRIVER_DIR)/%.c,$(BUILD_DIR)/drivers/%.o,$(filter $(DRIVER_DIR)/%.c,$(C_SRCS)))
BOOT_ASM_OBJS 	:= $(patsubst $(BOOT_DIR)/%.asm,$(BUILD_DIR)/boot/%.o,$(BOOT_ASM_SRCS))
KERNEL_ASM_OBJS := $(patsubst $(KERNEL_DIR)/%.asm,$(BUILD_DIR)/kernel/%.o,$(KERNEL_ASM_SRCS))

OBJS := \
    $(BOOT_ASM_OBJS) \
    $(KERNEL_ASM_OBJS) \
    $(KERNEL_OBJS) \
    $(LIB_OBJS) \
    $(DRIVER_OBJS)

# Build

all: $(ISO_IMAGE)

$(BUILD_DIR)/kernel/%.o: $(KERNEL_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/boot/%.o: $(BOOT_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(NASMFLAGS) $< -o $@

$(BUILD_DIR)/kernel/gdt/%.o: $(KERNEL_DIR)/gdt/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(NASMFLAGS) $< -o $@

$(BUILD_DIR)/kernel/idt/%.o: $(KERNEL_DIR)/idt/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(NASMFLAGS) $< -o $@

$(BUILD_DIR)/kernel/isr/%.o: $(KERNEL_DIR)/isr/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(NASMFLAGS) $< -o $@

$(BUILD_DIR)/libc/%.o: $(LIB_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/drivers/%.o: $(DRIVER_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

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
