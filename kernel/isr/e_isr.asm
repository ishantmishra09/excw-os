BITS 32

extern isr_handler
global isr0

isr0:
	cli
	pusha

	call isr_handler

	popa

	iretd
