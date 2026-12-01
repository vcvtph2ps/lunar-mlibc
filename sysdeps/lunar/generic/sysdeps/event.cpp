#include <errno.h>
#include <sys/event.h>

#include <lunar/syscall.h>
#include <mlibc/all-sysdeps.hpp>
#include <mlibc/sysdep-tags.hpp>

#include <sysdeps/lunar/generic/syscall-helpers.h>

namespace mlibc {

int Sysdeps<Kqueue>::operator()(int *fd) { SYSCALL_OUT_OR_ERROR(fd, SYSCALL_FS_KQUEUE); }

int Sysdeps<Kevent>::operator()(
    int kq,
    const struct kevent *changelist,
    size_t nchanges,
    struct kevent *eventlist,
    size_t nevents,
    const struct timespec *timeout,
    int *num_events
) {
	SYSCALL_OUT_OR_ERROR(
	    num_events,
	    SYSCALL_FS_KEVENT,
	    kq,
	    (uintptr_t)changelist,
	    nchanges,
	    (uintptr_t)eventlist,
	    nevents,
	    (uintptr_t)timeout
	);
}

} // namespace mlibc

extern "C" int kqueue(void) {
	int fd;
	if (int e = mlibc::sysdep<::Kqueue>(&fd); e) {
		errno = e;
		return -1;
	}
	return fd;
}

extern "C" int kevent(
    int kq,
    const struct kevent *changelist,
    size_t nchanges,
    struct kevent *eventlist,
    size_t nevents,
    const struct timespec *timeout
) {
	int num_events;
	if (int e = mlibc::sysdep<::Kevent>(
	        kq, changelist, nchanges, eventlist, nevents, timeout, &num_events
	    );
	    e) {
		errno = e;
		return -1;
	}
	return num_events;
}
