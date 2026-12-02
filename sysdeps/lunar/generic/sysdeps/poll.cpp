#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include <sys/event.h>

#include <bits/ensure.h>
#include <mlibc/all-sysdeps.hpp>
#include <mlibc/sysdep-tags.hpp>

extern "C" int epoll_shim_poll(struct pollfd *, nfds_t, int);
extern "C" int epoll_shim_ppoll(struct pollfd *, nfds_t, struct timespec const *, sigset_t const *);

namespace mlibc {

namespace {

bool poll_wants_read(short events) { return events & (POLLIN | POLLPRI | POLLRDNORM | POLLRDBAND); }

bool poll_wants_write(short events) { return events & (POLLOUT | POLLWRNORM | POLLWRBAND); }

short poll_read_revents(short events) {
	short revents = 0;
	if (events & POLLIN)
		revents |= POLLIN;
	if (events & POLLPRI)
		revents |= POLLPRI;
	if (events & POLLRDNORM)
		revents |= POLLRDNORM;
	if (events & POLLRDBAND)
		revents |= POLLRDBAND;
	return revents;
}

short poll_write_revents(short events) {
	short revents = 0;
	if (events & POLLOUT)
		revents |= POLLOUT;
	if (events & POLLWRNORM)
		revents |= POLLWRNORM;
	if (events & POLLWRBAND)
		revents |= POLLWRBAND;
	return revents;
}

int lunar_poll_wait(struct pollfd *fds, nfds_t count, const struct timespec *timeout) {
	int kq = kqueue();
	if (kq < 0)
		return -1;

	for (nfds_t i = 0; i < count; ++i)
		fds[i].revents = 0;

	if (count == 0) {
		if (timeout) {
			if (timeout->tv_sec != 0 || timeout->tv_nsec != 0)
				nanosleep(timeout, nullptr);
		} else {
			pause();
		}
		close(kq);
		return 0;
	}

	struct kevent *changes = (struct kevent *)malloc(count * 2 * sizeof(struct kevent));
	struct kevent *events = (struct kevent *)malloc(count * 2 * sizeof(struct kevent));
	if (!changes || !events) {
		free(changes);
		free(events);
		close(kq);
		errno = ENOMEM;
		return -1;
	}

	size_t nchanges = 0;
	for (nfds_t i = 0; i < count; ++i) {
		if (fds[i].fd < 0)
			continue;
		if (poll_wants_read(fds[i].events))
			EV_SET(
			    &changes[nchanges++],
			    (uintptr_t)fds[i].fd,
			    EVFILT_READ,
			    EV_ADD | EV_ONESHOT | EV_RECEIPT,
			    0,
			    0,
			    nullptr
			);
		if (poll_wants_write(fds[i].events))
			EV_SET(
			    &changes[nchanges++],
			    (uintptr_t)fds[i].fd,
			    EVFILT_WRITE,
			    EV_ADD | EV_ONESHOT | EV_RECEIPT,
			    0,
			    0,
			    nullptr
			);
	}

	if (nchanges > 0) {
		struct timespec zero = {0, 0};
		int n = kevent(kq, changes, nchanges, events, nchanges, &zero);
		if (n < 0) {
			int e = errno;
			free(changes);
			free(events);
			close(kq);
			errno = e;
			return -1;
		}

		for (int i = 0; i < n; ++i) {
			struct kevent &kev = events[i];
			if (!(kev.flags & EV_ERROR) || kev.data == 0)
				continue;

			for (nfds_t j = 0; j < count; ++j) {
				if (fds[j].fd < 0 || (int)kev.ident != fds[j].fd)
					continue;
				if (kev.data == EBADF) {
					if (fcntl(fds[j].fd, F_GETFL) < 0)
						fds[j].revents |= POLLNVAL;
				} else if (kev.data == ENODEV) {
					fds[j].revents |= (short)(fds[j].events & (POLLIN | POLLOUT));
				} else {
					fds[j].revents |= POLLERR;
				}
			}
		}
	}

	int nev = kevent(kq, nullptr, 0, events, count * 2, timeout);
	if (nev < 0) {
		int e = errno;
		free(changes);
		free(events);
		close(kq);
		errno = e;
		return -1;
	}

	for (int i = 0; i < nev; ++i) {
		struct kevent &kev = events[i];

		for (nfds_t j = 0; j < count; ++j) {
			if (fds[j].fd < 0 || (int)kev.ident != fds[j].fd)
				continue;

			short revents = 0;
			if (kev.filter == EVFILT_READ)
				revents = poll_read_revents(fds[j].events);
			else if (kev.filter == EVFILT_WRITE)
				revents = poll_write_revents(fds[j].events);
			if (kev.flags & EV_EOF)
				revents |= POLLHUP;

			fds[j].revents |= revents;
		}
	}

	int ready = 0;
	for (nfds_t i = 0; i < count; ++i) {
		if (fds[i].revents)
			++ready;
	}

	free(changes);
	free(events);
	close(kq);
	return ready;
}

} // namespace

extern "C" int __lunar_poll(struct pollfd *fds, nfds_t count, int timeout) {
	struct timespec ts;
	const struct timespec *tsp = nullptr;
	if (timeout >= 0) {
		ts.tv_sec = timeout / 1000;
		ts.tv_nsec = (long)(timeout % 1000) * 1000000L;
		tsp = &ts;
	}
	return lunar_poll_wait(fds, count, tsp);
}

extern "C" int __lunar_ppoll(
    struct pollfd *fds, nfds_t count, const struct timespec *timeout, const sigset_t *sigmask
) {
	sigset_t origmask;
	if (sigmask)
		sigprocmask(SIG_SETMASK, sigmask, &origmask);

	int r = lunar_poll_wait(fds, count, timeout);
	int saved = errno;

	if (sigmask)
		sigprocmask(SIG_SETMASK, &origmask, nullptr);

	errno = saved;
	return r;
}

int Sysdeps<Poll>::operator()(struct pollfd *fds, nfds_t count, int timeout, int *num_events) {
	int r = epoll_shim_poll(fds, count, timeout);
	if (r < 0)
		return errno;
	*num_events = r;
	return 0;
}

int Sysdeps<Ppoll>::operator()(
    struct pollfd *fds,
    nfds_t count,
    const struct timespec *ts,
    const sigset_t *sigmask,
    int *num_events
) {
	int r = epoll_shim_ppoll(fds, count, ts, sigmask);
	if (r < 0)
		return errno;
	*num_events = r;
	return 0;
}

} // namespace mlibc
