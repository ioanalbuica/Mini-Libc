// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>
#include <unistd.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */
	long r = -1;
	if (flags & O_CREAT) {
		int mode = 0;
		va_list args;
		va_start(args, flags);
		mode = va_arg(args, long);
		va_end(args);

		r = syscall(2, filename, flags, mode);
		if (r < 0) {
			errno = -r;
			return -1;
		}
		return r;
	}

	r = syscall(2, filename, flags);
	if (r < 0) {
		errno = -r;
		return -1;
	}
	return r;
}
