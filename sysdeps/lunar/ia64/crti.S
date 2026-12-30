.section .init
	.align 16
	.global _init
	.type _init, @function
_init:
	alloc r34 = ar.pfs, 0, 4, 0, 0
	mov r35 = r12
	mov r33 = b0
	;;

.section .fini
	.align 16
	.global _fini
	.type _fini, @function
_fini:
	alloc r34 = ar.pfs, 0, 4, 0, 0
	mov r35 = r12
	mov r33 = b0
	;;

.section .note.GNU-stack,"",%progbits
