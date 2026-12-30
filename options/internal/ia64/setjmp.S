#include "mlibc-asm/helpers.h"
#include "mlibc-asm/jmp_buf.h"

.macro SAVE_JMPBUF env, pfs
	mov r14 = \env
	mov r3 = b0
	st8 [r14] = r3, 8
	;;
	st8 [r14] = r12, 8
	;;
	st8 [r14] = r1, 8
	;;
	st8 [r14] = \pfs, 8
	;;
	st8 [r14] = r4, 8
	;;
	st8 [r14] = r5, 8
	;;
	st8 [r14] = r6, 8
	;;
	st8 [r14] = r7, 8
	;;
	st8 [r14] = r8, 8
	;;
	st8 [r14] = r9, 8
	;;
	st8 [r14] = r10, 8
	;;
	st8 [r14] = r11, 8
	;;
	st8 [r14] = r16, 8
	;;
	st8 [r14] = r17, 8
	;;
	st8 [r14] = r18, 8
	;;
	st8 [r14] = r19, 8
	;;
	st8 [r14] = r20, 8
	;;
	st8 [r14] = r21, 8
	;;
	st8 [r14] = r22, 8
	;;
	st8 [r14] = r23, 8
	;;
	st8 [r14] = r24, 8
	;;
	st8 [r14] = r25, 8
	;;
	st8 [r14] = r26, 8
	;;
	st8 [r14] = r27, 8
	;;
	st8 [r14] = r28, 8
	;;
.endm

.macro SAVE_RSE
	mov r16 = ar.rsc
	dep r17 = r0, r16, 0, 2
	;;
	mov ar.rsc = r17
	;;
	flushrs
	;;
	mov r18 = ar.bsp
	mov r19 = ar.rnat
	;;
	st8 [r14] = r18, 8
	st8 [r14] = r16, 8
	st8 [r14] = r19, 8
	;;
	mov ar.rsc = r16
.endm

.global __setjmp
.type __setjmp, @function
.proc __setjmp
__setjmp:
	mov r15 = ar.pfs
	SAVE_JMPBUF r32, r15
	SAVE_RSE
	st4 [r14] = r0
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp __setjmp

.global setjmp
.type setjmp, @function
.proc setjmp
setjmp:
	mov r15 = ar.pfs
	SAVE_JMPBUF r32, r15
	SAVE_RSE
	st4 [r14] = r0
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp setjmp

.global _setjmp
.type _setjmp, @function
.proc _setjmp
_setjmp:
	mov r15 = ar.pfs
	SAVE_JMPBUF r32, r15
	SAVE_RSE
	st4 [r14] = r0
	;;
	mov r8 = r0
	br.ret.sptk.many b0
	;;
.endp _setjmp

.global sigsetjmp
.type sigsetjmp, @function
.proc sigsetjmp
sigsetjmp:
	// Inputs: r32 = env, r33 = savesigs.
	alloc r38 = ar.pfs, 2, 5, 2, 0
	mov r34 = b0
	;;
	mov r35 = r1
	mov r36 = r32
	mov r37 = r33
	;;
	SAVE_JMPBUF r36, r38
	SAVE_RSE
	// Arguments for __sigsetjmp(env, savesigs): outputs map to r39/r40.
	mov r39 = r36
	mov r40 = r37
	;;
	br.call.sptk.many b0 = __sigsetjmp
	;;
	mov r1 = r35
	mov r8 = r0
	mov ar.pfs = r38
	mov b0 = r34
	;;
	br.ret.sptk.many b0
	;;
.endp sigsetjmp

.global longjmp
.type longjmp, @function
.proc longjmp
longjmp:
	// Inputs: r32 = env, r33 = value.
	mov r14 = r32
	;;
	// Put the RSE into enforced lazy mode and spill the dirty partition so
	// the register stack can be re-homed safely.
	mov r15 = ar.rsc
	dep r15 = r0, r15, 0, 2
	;;
	mov ar.rsc = r15
	;;
	flushrs
	;;
	// Restore the register-stack state
	// AR.BSPSTORE is set to the AR.BSP saved by setjmp, which discards everything above it and lets the final br.ret reload the caller's frame from the backing store
	adds r14 = JMP_BUF_RSE_OFFSET, r14
	;;
	ld8 r20 = [r14], 8	// ar.bsp
	ld8 r21 = [r14], 8	// ar.rsc
	ld8 r22 = [r14], 8	// ar.rnat
	;;
	mov ar.bspstore = r20
	mov ar.rnat = r22
	mov ar.rsc = r21
	;;
	// Restore the general registers, r14 still points at the env base
	mov r14 = r32
	;;
	ld8 r2 = [r14], 8	// rp
	;;
	ld8 r12 = [r14], 8	// sp
	;;
	ld8 r1 = [r14], 8	// gp
	;;
	ld8 r15 = [r14], 8	// ar.pfs
	;;
	mov ar.pfs = r15
	ld8 r4 = [r14], 8
	;;
	ld8 r5 = [r14], 8
	;;
	ld8 r6 = [r14], 8
	;;
	ld8 r7 = [r14], 8
	;;
	ld8 r8 = [r14], 8
	;;
	ld8 r9 = [r14], 8
	;;
	ld8 r10 = [r14], 8
	;;
	ld8 r11 = [r14], 8
	;;
	ld8 r16 = [r14], 8
	;;
	ld8 r17 = [r14], 8
	;;
	ld8 r18 = [r14], 8
	;;
	ld8 r19 = [r14], 8
	;;
	ld8 r20 = [r14], 8
	;;
	ld8 r21 = [r14], 8
	;;
	ld8 r22 = [r14], 8
	;;
	ld8 r23 = [r14], 8
	;;
	ld8 r24 = [r14], 8
	;;
	ld8 r25 = [r14], 8
	;;
	ld8 r26 = [r14], 8
	;;
	ld8 r27 = [r14], 8
	;;
	ld8 r28 = [r14]
	;;
	cmp.eq p6, p7 = r33, r0
	;;
(p6)	mov r33 = 1
	;;
	mov r8 = r33
	mov b0 = r2
	;;
	invala
	br.ret.sptk.many b0
	;;
.endp longjmp

.global _longjmp
.type _longjmp, @function
.proc _longjmp
_longjmp:
	br.cond.sptk.many longjmp
	;;
.endp _longjmp

GNU_STACK_NOTE()
