%include "arch/x86.inc"

BITS 32

global gdt_load

gdt_load:
	mov eax, [esp + 4]

	lgdt [eax]

	mov ax, GDT_KERNEL_DATA_SELECTOR

	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	mov ss, ax

	jmp GDT_KERNEL_CODE_SELECTOR:.flush

.flush:
	ret
