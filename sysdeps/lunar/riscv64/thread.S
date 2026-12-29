.weak __global_pointer$
.hidden __global_pointer$

.section .text
.global __mlibc_thread_entry
.type __mlibc_thread_entry, "function"
__mlibc_thread_entry:
	.option push
	.option norelax
	lla gp, __global_pointer$
	.option pop
	ld a0, 0(sp)
	ld a1, 8(sp)
	ld a2, 16(sp)
	addi sp, sp, 24
	call __mlibc_enter_thread
	unimp
.section .note.GNU-stack,"",%progbits
