#include "time_ssi.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#include <time.h>

uint64_t GetTimeMicroseconds(void) {
    return k_uptime_get() * 1000;
}

uint32_t GetTimeMilliseconds(void) {
    return k_uptime_get_32();
}

uint32_t GetSysTick(void) {
    return k_cycle_get_32();
}

int GetTimeString(const char *format, int bufferLen, char *buffer) {
    time_t curTime = time(NULL);
    struct tm *dateTime = localtime(&curTime);
    strftime(buffer, bufferLen, format, dateTime);
    return 0;
}

#endif
