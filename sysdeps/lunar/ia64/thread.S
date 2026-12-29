.section .text
.global __mlibc_thread_entry
.type __mlibc_thread_entry, @function
.proc __mlibc_thread_entry
__mlibc_thread_entry:
	.prologue
	.save ar.pfs, r32
	alloc r32 = ar.pfs, 0, 1, 3, 0
	;;
	mov r2 = sp
	ld8 r33 = [r2], 8
	ld8 r34 = [r2], 8
	ld8 r35 = [r2], 8
	br.call.sptk.many b0 = __mlibc_enter_thread
	;;
	br.ret.sptk.many b0
.endp __mlibc_thread_entry
.section .note.GNU-stack,"",%progbits
