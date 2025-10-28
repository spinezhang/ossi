#include "time_ssi.h"

#ifdef POSIX


uint64_t GetTimeMicroseconds(void) {
    struct timespec tv_date;

    clock_gettime( CLOCK_REALTIME, &tv_date);
    return (uint64_t) (tv_date.tv_sec * 1000000LL + (uint64_t) tv_date.tv_nsec/1000);
}

uint32_t GetTimeMilliseconds(void) {
    return (uint32_t)(GetTimeMicroseconds() / 1000);
}

int GetTimeString(const char *format, int bufferLen, char *buffer) {
    time_t t = time(NULL);
    struct tm dt;
    struct tm *pdt = localtime_r(&t, &dt);
    strftime(buffer, bufferLen, format, pdt);
    return 0;
}

void Timeout2Timespec(int timeout, struct timespec *result) {
    struct timespec timeval;
    int64_t newNsec;
    clock_gettime( CLOCK_REALTIME, &timeval);
    newNsec = timeval.tv_nsec + ((timeout % 1000) * 1000000);
    result->tv_sec = timeval.tv_sec + (timeout / 1000) + (newNsec / 1000000000);
    result->tv_nsec = newNsec % 1000000000;
}
#endif
