#include "../includes/codexion.h"
#include <sys/time.h>
#include <unistd.h>

long long get_time_ms(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return ((long long)tv.tv_sec * 1000
        + tv.tv_usec / 1000);
}


void precise_sleep(long long duration_ms)
{
    long long start;

    start = get_time_ms();
    while (get_time_ms() - start < duration_ms)
        usleep(500);
}
