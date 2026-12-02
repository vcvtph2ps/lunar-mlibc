#ifndef _SYS_EVENT_H
#define _SYS_EVENT_H

#include <stddef.h>
#include <stdint.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Filters. */
#define EVFILT_READ (-1)
#define EVFILT_WRITE (-2)
#define EVFILT_SIGNAL (-6)
#define EVFILT_TIMER (-7)

/* Change flags passed in the changelist. */
#define EV_ADD 0x0001u
#define EV_DELETE 0x0002u
#define EV_ENABLE 0x0004u
#define EV_DISABLE 0x0008u
#define EV_ONESHOT 0x0010u
#define EV_CLEAR 0x0020u
#define EV_RECEIPT 0x0040u

/* Flags returned in the eventlist. */
#define EV_EOF 0x8000u
#define EV_ERROR 0x4000u

struct kevent {
	uintptr_t ident;
	int16_t filter;
	uint16_t flags;
	uint32_t fflags;
	intptr_t data;
	void *udata;
};

#define EV_SET(KEVENTP, IDENT, FILTER, FLAGS, FFLAGS, DATA, UDATA)                                 \
	do {                                                                                           \
		struct kevent *__ev = (KEVENTP);                                                           \
		__ev->ident = (uintptr_t)(IDENT);                                                          \
		__ev->filter = (int16_t)(FILTER);                                                          \
		__ev->flags = (uint16_t)(FLAGS);                                                           \
		__ev->fflags = (uint32_t)(FFLAGS);                                                         \
		__ev->data = (intptr_t)(DATA);                                                             \
		__ev->udata = (void *)(UDATA);                                                             \
	} while (0)

#ifndef __MLIBC_ABI_ONLY

int kqueue(void);
int kqueue1(int flags);
int kevent(
    int kq,
    const struct kevent *changelist,
    size_t nchanges,
    struct kevent *eventlist,
    size_t nevents,
    const struct timespec *timeout
);

#endif /* !__MLIBC_ABI_ONLY */

#ifdef __cplusplus
}
#endif

#endif /* _SYS_EVENT_H */
