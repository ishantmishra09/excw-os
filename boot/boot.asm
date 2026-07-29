; Multiboot2 Entry

BITS 32

section .multiboot
align 8

multiboot_header:

	; Multiboot2 Magic
	dd 0xE85250D6

	; Architecture ( 0 = i386 )
	dd 0

	; Header Length
	dd multiboot_header_end - multiboot_header

	; Checksum
	dd -(0xE85250D6 + 0 + (multiboot_header_end - multiboot_header))

	; End tag
	dw 0
	dw 0
	dd 8

multiboot_header_end:


section .bss
align 16


stack_bottom:
	resb 16384			; 16 KB stack
stack_top:


section .text
global _start
extern kernel_main

_start:

	; Initialize stack
	mov esp, stack_top

	; Clear frame pointer
	xor ebp, ebp

	call kernel_main

.hang:
	cli
	hlt
	jmp .hang
