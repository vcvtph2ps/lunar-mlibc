.section .text
.global __mlibc_thread_entry
.type __mlibc_thread_entry, "function"
__mlibc_thread_entry:
	pop %rdi
	pop %rsi
	pop %rdx
	call __mlibc_enter_thread
	hlt
.section .note.GNU-stack,"",%progbits
