#ifndef _LOGGING_H
#define _LOGGING_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ERROR_LEVEL        1
#define WARN_LEVEL         2
#define DEBUG_LEVEL        3
#define TRACE_LEVEL        4

// LOG_TAG -- identify the log module, MUST defined before #include "log.h", e.g.
// #define LOG_TAG "sys"
// #include "log.h"
#ifndef LOG_TAG
#define LOG_TAG "sys"
#endif

typedef void (* LOG_OUTPUT_FUNC)(char *buffer, int logLength);
extern void InitLog(LOG_OUTPUT_FUNC logHookFunc);

#define LOG_BY_LEVEL(level,fmt,arg...) LogByLevel((char *)LOG_TAG,level,fmt,##arg)
#define LOGE(fmt,arg...) LOG_BY_LEVEL(ERROR_LEVEL,fmt,##arg)
#define LOGW(fmt,arg...) LOG_BY_LEVEL(WARN_LEVEL,fmt,##arg)
#define LOGD(fmt,arg...) LOG_BY_LEVEL(DEBUG_LEVEL,fmt,##arg)
#define LOGI(fmt,arg...) LOG_BY_LEVEL(TRACE_LEVEL,fmt,##arg)

extern void LogByLevel(char *tag, int level, const char *format, ...);
extern void LogData(const uint8_t *data, int length);
extern void SetLogLevel(int level);

#ifdef __cplusplus
}
#endif
#endif /* _LOGGING_H */



