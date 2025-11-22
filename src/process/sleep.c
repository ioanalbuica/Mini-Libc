#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>

unsigned int sleep(unsigned int seconds)
{
    struct timespec duration, rem;
    duration.tv_sec = seconds;
    long r = nanosleep(&duration, &rem);
    if (r < 0) {
        errno = -r;
        return rem.tv_sec;
    }
    return 0;
}

