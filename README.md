# EXCW OS

A tiny x86 kernel, built from scratch, booted with GRUB via Multiboot2.

It doesn't do much yet — it boots, sets up its core CPU structures, prints a banner, and then intentionally divides by zero to prove the exception handler works. That's the whole demo, and that's kind of the point: this is a learning project for understanding how an OS actually starts.

## What's in here

- **Bootloader** — 32-bit entry point with a Multiboot2 header, so GRUB can load it directly.
- **GDT** — a minimal Global Descriptor Table setup.
- **IDT / ISR** — interrupt handling, currently used to catch CPU exceptions (like divide-by-zero).
- **Terminal driver** — basic VGA text-mode output.
- **Logger** — leveled kernel logging (`debug` / `info` / `ok` / `warn` / `error`).
- **libc** — a couple of freestanding helpers (`kprintf`, `strlen`, `itoa`, etc.) since there's no standard library to lean on.

## Requirements

You'll need these installed:

- `gcc` (with 32-bit support)
- `nasm`
- `ld`
- `grub2-mkrescue`
- `qemu-system-x86_64`

## Building & running

```bash
make        # builds excw.iso
make run    # builds (if needed) and boots it in QEMU
make clean  # removes build artifacts and the ISO
```

On boot you should see a banner, a couple of "Loaded" log lines for the GDT and IDT, and then a divide-by-zero exception fire on purpose to confirm interrupts are wired up correctly.

## Project layout

```
boot/     bootloader entry point + linker script
kernel/   GDT, IDT, ISR, and the kernel logger
drivers/  VGA terminal driver
libc/     minimal freestanding C helpers
iso/      GRUB config for the bootable ISO
```

## Status

Early days. No paging, no memory allocator, no scheduler, no keyboard input yet — just the bones of a kernel.
