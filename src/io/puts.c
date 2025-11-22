// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>
#include <unistd.h>

int puts(char *str)
{
    int len = 0;
    while (str[len] != 0) {
        len++;
    }

    int r = syscall(1, 1, str, len);
    if (r < 0) {
        return -1;
    }

    r = syscall(1, 1, "\n", 1);
    if (r < 0) {
        return -1;
    }
    return r;
}
