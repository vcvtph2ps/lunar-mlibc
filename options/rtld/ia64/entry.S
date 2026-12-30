#include "mlibc-asm/helpers.h"

PROC_START_NOCFI(_start)
	.prologue
	.save ar.pfs, r32
	mov r13 = r0
	alloc r32 = ar.pfs, 0, 1, 1, 0
	br.call.sptk.many b0 = relocateSelf
	;;
	mov r33 = sp
	br.call.sptk.many b0 = interpreterMain
	;;
	ld8 r14 = [r8], 8
	;;
	ld8 r1 = [r8]
	mov b6 = r14
	br.call.sptk.many b0 = b6
	;;
PROC_END_NOCFI(_start)

GNU_STACK_NOTE()
