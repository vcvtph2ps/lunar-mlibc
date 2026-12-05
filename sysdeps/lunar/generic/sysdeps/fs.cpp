#include "abi-bits/fcntl.h"
#include "abi-bits/ioctls.h"
#include "frg/logging.hpp"
#include "lunar/syscall.h"
#include "mlibc/debug.hpp"
#include "mlibc/fsfd_target.hpp"
#include "mlibc/sysdep-tags.hpp"
#include <errno.h>
#include <mlibc/all-sysdeps.hpp>
#include <string.h>
#include <sysdeps/lunar/generic/syscall-helpers.h>

namespace mlibc {

int Sysdeps<Open>::operator()(const char *pathname, int flags, mode_t mode, int *fd) {
	SYSCALL_OUT_OR_ERROR(fd, SYSCALL_FS_OPEN, (uintptr_t)pathname, flags, mode);
}

int Sysdeps<OpenDir>::operator()(const char *path, int *fd) {
	SYSCALL_OUT_OR_ERROR(fd, SYSCALL_FS_OPEN, (uintptr_t)path, O_RDONLY | O_DIRECTORY, 0600);
}

int Sysdeps<Read>::operator()(int fd, void *buff, size_t count, ssize_t *bytes_read) {
	SYSCALL_OUT_OR_ERROR(bytes_read, SYSCALL_FS_READ, fd, (uintptr_t)buff, count);
}

int Sysdeps<Write>::operator()(int fd, const void *buff, size_t count, ssize_t *bytes_written) {
	SYSCALL_OUT_OR_ERROR(bytes_written, SYSCALL_FS_WRITE, fd, (uintptr_t)buff, count);
}

int Sysdeps<Close>::operator()(int fd) { SYSCALL_OR_ERROR(SYSCALL_FS_CLOSE, fd); }

int Sysdeps<Seek>::operator()(int fd, off_t offset, int whence, off_t *new_offset) {
	SYSCALL_OUT_OR_ERROR(new_offset, SYSCALL_FS_SEEK, fd, offset, whence);
}

int Sysdeps<GetCwd>::operator()(char *buffer, size_t size) {
	SYSCALL_OR_ERROR(SYSCALL_FS_GETCWD, (uintptr_t)buffer, size);
}
int Sysdeps<Chdir>::operator()(const char *path) {
	SYSCALL_OR_ERROR(SYSCALL_FS_CHDIR, (uintptr_t)path);
}

int Sysdeps<Dup>::operator()(int fd, int flags, int *newfd) {
	__ensure(flags == 0);
	SYSCALL_OUT_OR_ERROR(newfd, SYSCALL_FS_DUP, fd, flags);
}

int Sysdeps<Dup2>::operator()(int fd, int flags, int newfd) {
	SYSCALL_OR_ERROR(SYSCALL_FS_DUP2, fd, flags, newfd);
}

int Sysdeps<Fcntl>::operator()(int fd, int command, va_list args, int *result) {
	uintptr_t argument = va_arg(args, uintptr_t);
	SYSCALL_OUT_OR_ERROR(result, SYSCALL_FS_FCNTL, fd, command, argument);
}

int Sysdeps<Access>::operator()(const char *path, int mode) {
	SYSCALL_OR_ERROR(SYSCALL_FS_ACCESS, (uintptr_t)path, mode);
}

int Sysdeps<Faccessat>::operator()(int dirfd, const char *pathname, int mode, int flags) {
	SYSCALL_OR_ERROR(SYSCALL_FS_FACCESSAT, dirfd, (uintptr_t)pathname, mode, flags);
}

int Sysdeps<ReadEntries>::operator()(int fd, void *buffer, size_t max_size, size_t *bytes_read) {
	SYSCALL_OUT_OR_ERROR(bytes_read, SYSCALL_FS_GETDENTS, fd, (uintptr_t)buffer, max_size);
}

int Sysdeps<Readlinkat>::operator()(
    int dirfd, const char *path, void *buffer, size_t max_size, ssize_t *length
) {
	SYSCALL_OUT_OR_ERROR(
	    length, SYSCALL_FS_READLINKAT, dirfd, (uintptr_t)path, (uintptr_t)buffer, max_size
	);
}

int
Sysdeps<Readlink>::operator()(const char *path, void *buffer, size_t max_size, ssize_t *length) {
	return sysdep<Readlinkat>(AT_FDCWD, path, buffer, max_size, length);
}

int Sysdeps<Ftruncate>::operator()(int fd, size_t size) {
	SYSCALL_OR_ERROR(SYSCALL_FS_FTRUNCATE, fd, size);
}

int Sysdeps<Pipe>::operator()(int *fds, int flags) {
	SYSCALL_OR_ERROR(SYSCALL_FS_PIPE, (uintptr_t)fds, flags);
}

int Sysdeps<Stat>::operator()(
    fsfd_target fsfdt, int fd, const char *path, int flags, struct stat *statbuf
) {
	syscall_result res;

	switch (fsfdt) {
		case mlibc::fsfd_target::fd:
			res = syscall(SYSCALL_FS_STAT, fd, (uintptr_t)statbuf, flags);
			break;
		case mlibc::fsfd_target::path:
			res = syscall(SYSCALL_FS_STAT_AT, AT_FDCWD, (uintptr_t)path, (uintptr_t)statbuf, flags);
			break;
		case mlibc::fsfd_target::fd_path:
			res = syscall(SYSCALL_FS_STAT_AT, fd, (uintptr_t)path, (uintptr_t)statbuf, flags);
			break;
		default:
			mlibc::infoLogger() << "mlibc: stat: Unknown fsds_target: " << (int)fsfdt
			                    << frg::endlog;
			return ENOSYS;
	}

	if (res.is_error) {
		return res.value;
	}

	return res.value;
}

int Sysdeps<Rename>::operator()(const char *path, const char *new_path) {
	SYSCALL_OR_ERROR(SYSCALL_FS_RENAME, (uintptr_t)path, (uintptr_t)new_path);
}

int Sysdeps<Renameat>::operator()(
    int olddirfd, const char *old_path, int newdirfd, const char *new_path
) {
	SYSCALL_OR_ERROR(
	    SYSCALL_FS_RENAMEAT, olddirfd, (uintptr_t)old_path, newdirfd, (uintptr_t)new_path
	);
}

int Sysdeps<Unlinkat>::operator()(int dirfd, const char *path, int flags) {
	SYSCALL_OR_ERROR(SYSCALL_FS_UNLINK, dirfd, (uintptr_t)path, flags);
}

int Sysdeps<Ioctl>::operator()(int fd, unsigned long request, void *arg, int *result) {
	SYSCALL_OUT_OR_ERROR(result, SYSCALL_FS_IOCTL, fd, request, (uintptr_t)arg);
}

}; // namespace mlibc
