/*
 * Minimal <sys/cdefs.h> shim for building epoll-shim against mlibc, which does
 * not ship this header. Only the handful of macros used by the vendored
 * <sys/queue.h> and <sys/tree.h> are provided.
 */
#ifndef _SYS_CDEFS_H_
#define _SYS_CDEFS_H_

#include <stdint.h>

/* The vendored <sys/tree.h> uses FreeBSD's internal pointer-sized type. */
typedef uintptr_t __uintptr_t;

#define __BEGIN_DECLS
#define __END_DECLS

#define __unused __attribute__((unused))

#define __containerof(ptr, type, member) \
	((type *)((char *)(ptr) - __builtin_offsetof(type, member)))

#endif /* _SYS_CDEFS_H_ */
