#include "log.h"
#include "time_ssi.h"
#include "memory_ssi.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

static int LogLevel = TRACE_LEVEL;
static LOG_OUTPUT_FUNC LogHookFunc = NULL;

void SetLogLevel(int level) {
    LogLevel = level;
}

void InitLog(LOG_OUTPUT_FUNC logFunc) {
    LogHookFunc = logFunc;
}

static const char *defaulTag = "sys";
void LogByLevel(char *tag, int level, const char *format, ...) {    
    if (level > LogLevel)
        return;
    if (tag == NULL) {
        tag = (char *)defaulTag;
    }
    #define LOG_BUFER_SIZE 400
    char *logBuf = (char *)MemAlloc(LOG_BUFER_SIZE);
    if (logBuf == NULL) {
        return;
    }
    memset(logBuf, 0, LOG_BUFER_SIZE);
    GetTimeString("%Y-%m-%d-%H:%M:%S", 30, logBuf);
    // sprintf(timeStr, "%d ", level);
    int timeLen = strlen(logBuf);
    va_list ap;
    va_start(ap, format);
    vsnprintf(logBuf+timeLen, LOG_BUFER_SIZE-timeLen-1, format, ap);
    // logBuf[strlen(logBuf)] = '\n';
    va_end(ap);

    if (LogHookFunc != NULL) {
        LogHookFunc(logBuf, strlen(logBuf));
    } else {
        printf("%s", logBuf);
    }
    MemFree(logBuf);
}

void LogData(const uint8_t *data, int length) {
    char *dataStr = (char *) MemAlloc(length * 3 + 1);
    char *offset = dataStr;
    for (int i = 0; i < length; i++) {
        if (i != 0 && i % 8 == 0) {
            *offset++ = '\t';
        }
        if (i != 0 && i % 16 == 0) {
            *offset++ = '\n';
        }
        snprintf(offset, 4, "%2X,", data[i]);
        offset += 3;
    }
    LOGI("%s", dataStr);
    MemFree(dataStr);
}
