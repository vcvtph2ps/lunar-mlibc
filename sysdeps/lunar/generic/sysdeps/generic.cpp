
#include <bits/ansi/timespec.h>
#include <cstdint>
#include <errno.h>
#include <lunar/syscall.h>
#include <mlibc/all-sysdeps.hpp>
#include <mlibc/tcb.hpp>
#include <string.h>
#include <sysdeps/lunar/generic/syscall-helpers.h>

namespace mlibc {

[[noreturn]] void Sysdeps<Exit>::operator()(int status) {
	syscall(SYSCALL_PROC_EXIT, status);
	__builtin_unreachable();
}

void Sysdeps<LibcLog>::operator()(const char *message) {
	syscall(SYSCALL_SYS_DEBUG_LOG, (uintptr_t)message);
}

[[noreturn]] void Sysdeps<LibcPanic>::operator()() {
	sysdep<LibcLog>("mlibc: panic");
	sysdep<Exit>(1);
}

int Sysdeps<TpSet>::operator()(void *pointer) {
#if defined(__riscv) && __riscv_xlen == 64
	asm volatile("mv tp, %0" ::"r"(pointer));
	return 0;
#elif defined(__ia64__)
	asm volatile("mov r13 = %0" ::"r"(pointer) : "memory");
	return 0;
#else
	SYSCALL_OR_ERROR(SYSCALL_SYS_TCB_SET, (uintptr_t)pointer);
#endif
}

int Sysdeps<ClockGet>::operator()(int clock, time_t *secs, long *nanos) {
	struct timespec timespec;
	syscall_result res = syscall(SYSCALL_SYS_CLOCK_GETTIME, (uint64_t)clock, (uintptr_t)&timespec);
	if (res.is_error) {
		return res.value;
	}

	*secs = timespec.tv_sec;
	*nanos = timespec.tv_nsec;
	return 0;
}

int Sysdeps<Sleep>::operator()(int clock, time_t *secs, long *nanos) {
	struct timespec req = {.tv_sec = *secs, .tv_nsec = *nanos};

	syscall_result res = syscall(SYSCALL_SYS_SLEEP, (uint64_t)clock, (uintptr_t)&req);
	if (res.is_error && res.value != EINTR) {
		return res.value;
	}

	*secs = req.tv_sec;
	*nanos = req.tv_nsec;
	return res.value;
}

int Sysdeps<Pause>::operator()() {
	syscall_result res = syscall(SYSCALL_SYS_PAUSE);
	return res.value;
}

int Sysdeps<Uname>::operator()(struct utsname *buf) {
	SYSCALL_OR_ERROR(SYSCALL_SYS_UNAME, (uintptr_t)buf);
}

} // namespace mlibc
