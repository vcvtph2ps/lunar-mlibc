.section .init
	;;
	mov ar.pfs = r34
	mov b0 = r33
	mov r12 = r35
	br.ret.sptk.many b0

.section .fini
	;;
	mov ar.pfs = r34
	mov b0 = r33
	mov r12 = r35
	br.ret.sptk.many b0

.section .note.GNU-stack,"",%progbits
