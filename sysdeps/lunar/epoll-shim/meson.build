# Vendored from https://github.com/jiixyj/epoll-shim (commit 18159584bb3d17e601b9315a7398ace018251bdc
# This sucks, but it's better than forcefully linking every program against epoll-shim
epoll_shim_include_dirs = include_directories(
	'include',
	'src',
	'external/queue-macros/include',
	'external/tree-macros/include',
	'external/cdefs/include',
)

epoll_shim_sources = files(
	'src/epoll.c',
	'src/epollfd_ctx.c',
	'src/epoll_shim_ctx.c',
	'src/kqueue_event.c',
	'src/signalfd.c',
	'src/signalfd_ctx.c',
	'src/timespec_util.c',
	'src/eventfd.c',
	'src/eventfd_ctx.c',
	'src/timerfd.c',
	'src/timerfd_ctx.c',
	'src/rwlock.c',
	'src/wrap.c',
	'src/compat_kqueue1.c',
	'src/compat_sigops.c',
)

if not headers_only
	libc_sublibs += static_library('epoll-shim',
		epoll_shim_sources,
		pic: true,
		include_directories: libc_include_dirs + [
			epoll_shim_include_dirs,
			include_directories('../../../options/ansi/include'),
			include_directories('../../../options/posix/include'),
			include_directories('../../../options/glibc/include'),
		],
		c_args: mlibc_c_args + [
			'-D_GNU_SOURCE',
			'-Derrno_t=int',
			'-DEPOLL_SHIM_DISABLE_WRAPPER_MACROS',
			'-DCOMPAT_ENABLE_SIGOPS',
			'-include', meson.current_source_dir() / 'src/compat_sigops.h',
			'-DQUIRK_EVFILT_TIMER_DISALLOWS_ONESHOT_TIMEOUT_ZERO',
			'-Wno-unused-parameter',
		],
		dependencies: libc_deps,
		link_args: mlibc_link_args,
	)
endif

if not no_headers
	install_headers(
		'include/sys/epoll.h',
		'include/sys/eventfd.h',
		'include/sys/signalfd.h',
		'include/sys/timerfd.h',
		subdir: 'sys',
	)
	install_headers(
		'include/epoll-shim/detail/common.h',
		'include/epoll-shim/detail/poll.h',
		'include/epoll-shim/detail/read.h',
		'include/epoll-shim/detail/write.h',
		subdir: 'epoll-shim/detail',
	)
endif
