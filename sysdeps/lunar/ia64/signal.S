#include <lunar/syscall.h>

.global __mlibc_restorer
.type __mlibc_restorer, @function
__mlibc_restorer:
	mov r15 = SYSCALL_PROC_SIG_RETURN
	;;
	break 0
	;;

#include <mlibc-asm/helpers.h>
GNU_STACK_NOTE()
