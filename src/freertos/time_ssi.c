#ifdef __FREERTOS__
#include <time.h>

#include "time_ssi.h"
#include "FreeRTOS.h"
#include "task.h"

uint64_t GetTimeMicroseconds(void) {
    TimeOut_t xCurrentTime = { 0 };
    vTaskSetTimeOutState(&xCurrentTime);
    uint64_t ulTickCount = (uint64_t)(xCurrentTime.xOverflowCount) << (sizeof(TickType_t) * 8);
    ulTickCount += xCurrentTime.xTimeOnEntering;
    ulTickCount *= 1000000;
    ulTickCount /= configTICK_RATE_HZ;
    return (uint64_t)ulTickCount;
}

uint32_t GetTimeMilliseconds(void) {
    return pdTICKS_TO_MS(xTaskGetTickCount());
}

uint32_t GetSysTick(void) {
    return xTaskGetTickCount();
}


int GetTimeString(const char *format, int bufferLen, char *buffer) {
    time_t curTime = time (NULL);
    struct tm *dateTime = localtime(&curTime);
    strftime(buffer, bufferLen, format, dateTime);
    return 0;
}
#endif
