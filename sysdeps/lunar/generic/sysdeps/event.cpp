#include <errno.h>
#include <sys/event.h>

#include <lunar/syscall.h>
#include <mlibc/all-sysdeps.hpp>
#include <mlibc/sysdep-tags.hpp>

#include <sysdeps/lunar/generic/syscall-helpers.h>

extern "C" int kqueue1(int flags) {
	syscall_result res = syscall(SYSCALL_FS_KQUEUE, flags);
	if (res.is_error) {
		errno = res.value;
		return -1;
	}
	return res.value;
}
extern "C" int kqueue() { return kqueue1(0); }

extern "C" int kevent(
    int kq,
    const struct kevent *changelist,
    size_t nchanges,
    struct kevent *eventlist,
    size_t nevents,
    const struct timespec *timeout
) {

	syscall_result res = syscall(
	    SYSCALL_FS_KEVENT,
	    kq,
	    (uintptr_t)changelist,
	    nchanges,
	    (uintptr_t)eventlist,
	    nevents,
	    (uintptr_t)timeout
	);
	if (res.is_error) {
		errno = res.value;
		return -1;
	}
	return res.value;
}
