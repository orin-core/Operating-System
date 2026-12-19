.section .text
.global _start

_start:
	movq %rcx, EFIImageHandle(%rip)
	movq %rdx, EFISystemTable(%rip)

	subq $40, %rsp
	call Main
	addq $40, %rsp

	ret



.section .bss
.align 8

.global EFISystemTable
.global EFIImageHandle

EFISystemTable:
	.quad 0

EFIImageHandle:
	.quad 0
