.section .text
.global _start
.type _start, @function
.proc _start
_start:
	.prologue
	.save ar.pfs, r32
	alloc r32 = ar.pfs, 0, 1, 2, 0
	movl r33 = @fptr(main)
	mov r34 = sp
	br.call.sptk.many b0 = __mlibc_entry
	;;
.endp _start

.section .note.GNU-stack,"",%progbits
