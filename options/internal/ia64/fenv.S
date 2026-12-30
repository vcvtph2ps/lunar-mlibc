#include "mlibc-asm/helpers.h"

.global fegetround
.type fegetround, @function
.proc fegetround
fegetround:
	mov r14 = ar.fpsr
	movl r15 = 0xc00
	;;
	and r8 = r14, r15
	br.ret.sptk.many b0
	;;
.endp fegetround

.global __fesetround
.type __fesetround, @function
.proc __fesetround
__fesetround:
	mov r14 = ar.fpsr
	movl r15 = 0xfffffffffffff3ff
	;;
	and r14 = r14, r15
	or r14 = r14, r32
	;;
	mov ar.fpsr = r14
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp __fesetround

.global fetestexcept
.type fetestexcept, @function
.proc fetestexcept
fetestexcept:
	mov r14 = ar.fpsr
	;;
	shr.u r14 = r14, 13
	;;
	and r8 = r14, r32
	br.ret.sptk.many b0
	;;
.endp fetestexcept

.global feclearexcept
.type feclearexcept, @function
.proc feclearexcept
feclearexcept:
	mov r14 = ar.fpsr
	;;
	shl r15 = r32, 13
	;;
	andcm r14 = r14, r15
	;;
	mov ar.fpsr = r14
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp feclearexcept

.global feraiseexcept
.type feraiseexcept, @function
.proc feraiseexcept
feraiseexcept:
	mov r14 = ar.fpsr
	;;
	shl r15 = r32, 13
	;;
	or r14 = r14, r15
	;;
	mov ar.fpsr = r14
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp feraiseexcept

.global fegetenv
.type fegetenv, @function
.proc fegetenv
fegetenv:
	mov r14 = ar.fpsr
	;;
	st8 [r32] = r14
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp fegetenv

.global fesetenv
.type fesetenv, @function
.proc fesetenv
fesetenv:
	movl r15 = 0xffffffffffffffff
	;;
	cmp.eq p6, p7 = r32, r15
	;;
(p6)	movl r14 = 0x9804C0270033F
(p7)	ld8 r14 = [r32]
	;;
	mov ar.fpsr = r14
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp fesetenv

GNU_STACK_NOTE()
