#include <errno.h>
#include <mlibc/all-sysdeps.hpp>
#include <sysdeps/lunar/generic/syscall-helpers.h>

namespace mlibc {
int Sysdeps<VmMap>::operator()(
    void *hint, size_t size, int prot, int flags, int fd, off_t offset, void **window
) {
	// @note: we cast to a uintptr_t* from a void** because macro funny :^)
	SYSCALL_OUT_OR_ERROR(
	    (uintptr_t *)window, SYSCALL_VM_MAP, (uintptr_t)hint, size, prot, flags, fd, offset
	);
	return 0;
}

int Sysdeps<VmUnmap>::operator()(void *pointer, size_t size) {
	SYSCALL_OR_ERROR(SYSCALL_VM_UNMAP, (uintptr_t)pointer, size);
}

int Sysdeps<VmProtect>::operator()(void *pointer, size_t size, int prot) {
	SYSCALL_OR_ERROR(SYSCALL_VM_PROTECT, (uintptr_t)pointer, size, prot);
}

int Sysdeps<AnonAllocate>::operator()(size_t size, void **pointer) {
	size += 4096 - (size % 4096);
	return sysdep<VmMap>(NULL, size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, 0, 0, pointer);
}

int Sysdeps<AnonFree>::operator()(void *pointer, size_t size) {
	size += 4096 - (size % 4096);
	return sysdep<VmUnmap>(pointer, size);
}

int Sysdeps<FutexWake>::operator()(int *pointer, bool all) {
	uint32_t count = all ? UINT32_MAX : 1;
	syscall_result res = syscall(
	    SYSCALL_SYS_FUTEX_WAKE, (uintptr_t)pointer, count, SYSCALL_FUTEX_PRIVATE_FLAG
	);
	if (res.is_error) {
		return res.value;
	}
	return 0;
}

int Sysdeps<FutexWait>::operator()(int *pointer, int expected, const struct timespec *time) {
	// The kernel takes a relative timeout in nanoseconds, with UINT64_MAX meaning "wait forever".
	uint64_t timeout_ns = UINT64_MAX;
	if (time) {
		if (time->tv_sec < 0 || time->tv_nsec < 0 || time->tv_nsec >= 1000000000) {
			return EINVAL;
		}

		uint64_t secs = (uint64_t)time->tv_sec;
		uint64_t nanos = (uint64_t)time->tv_nsec;
		if (secs > (UINT64_MAX - nanos) / 1000000000ull) {
			timeout_ns = UINT64_MAX - 1;
		} else {
			timeout_ns = secs * 1000000000ull + nanos;
		}
	}

	syscall_result res = syscall(
	    SYSCALL_SYS_FUTEX_WAIT, (uintptr_t)pointer, (uint32_t)expected, timeout_ns,
	    SYSCALL_FUTEX_PRIVATE_FLAG
	);
	if (res.is_error) {
		return res.value;
	}
	return 0;
}
}; // namespace mlibc
