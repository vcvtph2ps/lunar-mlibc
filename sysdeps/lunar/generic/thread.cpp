#include <bits/ensure.h>
#include <errno.h>
#include <lunar/syscall.h>
#include <mlibc/all-sysdeps.hpp>
#include <mlibc/tcb.hpp>
#include <mlibc/threads.hpp>
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sysdeps/lunar/generic/syscall-helpers.h>

#define DEFAULT_THREAD_STACK_SIZE (2 * 1024 * 1024)

extern "C" void __mlibc_thread_entry();

extern "C" void __mlibc_enter_thread(void *entry, void *user_arg, void *tp) {
	if (mlibc::sysdep<TpSet>(tp))
		__ensure(!"failed to set tp for new thread");

	auto tcb = mlibc::tp_to_tcb(tp);

	while (__atomic_load_n(&tcb->tid, __ATOMIC_RELAXED) == 0)
		mlibc::sysdep<FutexWait>(&tcb->tid, 0, nullptr);

	__atomic_fetch_or(&tcb->cancelBits, tcbCancelEnableBit, __ATOMIC_RELAXED);

	tcb->invokeThreadFunc(entry, user_arg);
	mlibc::thread_exit(tcb->returnValue);
}

namespace mlibc {

int Sysdeps<PrepareStack>::operator()(
    void **stack,
    void *entry,
    void *user_arg,
    void *tp,
    size_t *stack_size,
    size_t *guard_size,
    void **stack_base
) {
	*guard_size = 0;

	if (!*stack_size)
		*stack_size = DEFAULT_THREAD_STACK_SIZE;

	void *base;
	if (*stack) {
		base = *stack;
	} else {
		if (int e = sysdep<VmMap>(
		        nullptr,
		        *stack_size,
		        PROT_READ | PROT_WRITE,
		        MAP_PRIVATE | MAP_ANONYMOUS,
		        -1,
		        0,
		        &base
		    ))
			return e;
	}

	*stack_base = base;

	uintptr_t sp = reinterpret_cast<uintptr_t>(base) + *stack_size;
	sp &= ~(uintptr_t)0xf;

	auto *sp_ptr = reinterpret_cast<uintptr_t *>(sp);
	*--sp_ptr = reinterpret_cast<uintptr_t>(tp);
	*--sp_ptr = reinterpret_cast<uintptr_t>(user_arg);
	*--sp_ptr = reinterpret_cast<uintptr_t>(entry);
	*stack = sp_ptr;

	return 0;
}

int Sysdeps<Clone>::operator()(void *tp, pid_t *pid_out, void *stack) {
	syscall_result res = syscall(
	    SYSCALL_PROC_THREAD_CREATE,
	    (uintptr_t)__mlibc_thread_entry,
	    (uintptr_t)stack,
	    (uintptr_t)tp,
	    0
	);
	if (res.is_error)
		return res.value;

	*pid_out = (pid_t)res.value;
	return 0;
}

[[noreturn]] void Sysdeps<ThreadExit>::operator()() {
	syscall(SYSCALL_PROC_THREAD_EXIT, 0);
	__builtin_unreachable();
}

} // namespace mlibc
