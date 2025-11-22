// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int truncate(const char *path, off_t length)
{
	/* TODO: Implement truncate(). */
	long r = syscall(76, path, length);
	if (r < 0) {
		errno = -r;
		return -1;
	}
	return r;
}
