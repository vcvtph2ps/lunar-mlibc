#ifndef EPOLL_SHIM_EXPORT_H
#define EPOLL_SHIM_EXPORT_H

/*
 * epoll-shim is compiled directly into libc for Lunar, so its entry points
 * always need default visibility.
 */
#define EPOLL_SHIM_EXPORT __attribute__((visibility("default")))
#define EPOLL_SHIM_NO_EXPORT __attribute__((visibility("hidden")))

#endif /* EPOLL_SHIM_EXPORT_H */
