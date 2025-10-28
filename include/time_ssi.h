#ifndef time_ssi_H__
#define time_ssi_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

uint64_t GetTimeMicroseconds(void);

uint32_t GetTimeMilliseconds(void);

uint32_t GetSysTick(void);

int GetTimeString(const char *format, int bufferLen, char *buffer);

#ifdef POSIX
#include <time.h>
void Timeout2Timespec(int timeout, struct timespec *result);
#endif

#ifdef __cplusplus
}
#endif

#endif /*time_ssi_H__*/

