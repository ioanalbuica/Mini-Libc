#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>

int nanosleep(const struct timespec *req, struct timespec *rem)
{
    long r = syscall(35, req, rem);
    if (r < 0) {
        errno = -r;
        return -1;
    }
    return 0;
}
