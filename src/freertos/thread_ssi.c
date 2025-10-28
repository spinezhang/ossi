#include "thread_ssi.h"

#ifdef __FREERTOS__
#include <stdio.h>
#include <assert.h>
#include <stdarg.h>

#include "FreeRTOS.h"
#include "task.h"

#define DEFAULT_STACK_SIZE 1024
#define LOCK_THREAD()   taskENTER_CRITICAL()
#define UNLOCK_THREAD() taskEXIT_CRITICAL()

typedef struct {
    TaskHandle_t osThreadId;
    ThreadEntry entryFunc;
    int priority;
    void *userParam;
} TheadObject;

static void threadEntry(void *threadObj) {
    ((TheadObject *)threadObj)->entryFunc(((TheadObject *)threadObj)->userParam);

    vTaskDelete(NULL);
    vPortFree(threadObj);
}

ThreadId ThreadCreate(char *threadName, ThreadEntry entryFunc,int stackSize, int priority, void *userParam) {
    assert(entryFunc && priority <= 255);
    if (stackSize <= 0)
        stackSize = DEFAULT_STACK_SIZE;

    TheadObject *threadObj = (TheadObject *)pvPortMalloc(sizeof(TheadObject));
    if (NULL == threadObj) {
        return 0;
    }

    threadObj->priority = priority;
    threadObj->entryFunc = entryFunc;
    threadObj->userParam = userParam;

    if( xTaskCreate(threadEntry, threadName, (uint16_t)stackSize, threadObj, priority, &threadObj->osThreadId) != pdPASS) {
        vPortFree(threadObj);
        return 0;
    }

    return (ThreadId)threadObj;
}

int ThreadDestroy(ThreadId threadId) {
    assert(threadId);

    TheadObject *theadObj = (TheadObject *)threadId;
    LOCK_THREAD();
    // vTaskDelete((TaskHandle_t)theadObj->osThreadId);

    vPortFree(theadObj);
    UNLOCK_THREAD();
    return 0;
}

int ThreadPrioritySet(ThreadId threadId, int priority) {
    assert(threadId);

    TheadObject *theadObj = (TheadObject *)threadId;
    vTaskPrioritySet(theadObj->osThreadId, priority);

    return 0;
}

int ThreadPriorityGet(ThreadId threadId) {
    assert(threadId);

    TheadObject *theadObj = (TheadObject *)threadId;
    return theadObj->priority;
}

int ThreadSleep(int milliseconds) {
    vTaskDelay((configTICK_RATE_HZ*milliseconds)/1000);

    return 0;
}

int ThreadSuspend(ThreadId threadId) {
    (void)threadId;

    TheadObject *threadObj = (TheadObject *)threadId;
    vTaskSuspend((TaskHandle_t)threadObj->osThreadId);
    return 0;
}

int ThreadResume(ThreadId threadId) {
    (void)threadId;

    TheadObject *threadObj = (TheadObject *)threadId;
    vTaskResume((TaskHandle_t)threadObj->osThreadId);
    
    return 0;
}

#define FREE_RTOS_IDLE_STACK_SZIE 128
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize ) {
/* If the buffers to be provided to the Idle task are declared inside this
function then they must be declared static - otherwise they will be allocated on
the stack and so not exists after this function exits. */
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[ FREE_RTOS_IDLE_STACK_SZIE ];

    /* Pass out a pointer to the StaticTask_t structure in which the Idle task's
    state will be stored. */
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;

    /* Pass out the array that will be used as the Idle task's stack. */
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;

    /* Pass out the size of the array pointed to by *ppxIdleTaskStackBuffer.
    Note that, as the array is necessarily of type StackType_t,
    configMINIMAL_STACK_SIZE is specified in words, not bytes. */
    *pulIdleTaskStackSize = FREE_RTOS_IDLE_STACK_SZIE;
}

void OsKernelStart(void) {
    vTaskStartScheduler();
}

// void vAssertCalled( void )
// {
//     volatile unsigned long looping = 0;
//     taskENTER_CRITICAL();
//     {
//         /* Use the debugger to set ul to a non-zero value in order to step out
//                 of this function to determine why it was called. */
//         while( looping == 0LU )
//         {
//             portNOP();
//         }
//     }
//     taskEXIT_CRITICAL();
// }
/*-----------------------------------------------------------*/
void vLoggingPrintf( const char *pcFormat, ... )
{
        va_list arg;

        va_start( arg, pcFormat );
        vprintf( pcFormat, arg );
        va_end( arg );
}

void vApplicationMallocFailedHook( void )
{
    /* Called if a call to pvPortMalloc() fails because there is insufficient
    free memory available in the FreeRTOS heap.  pvPortMalloc() is called
    internally by FreeRTOS API functions that create tasks, queues, software
    timers, and semaphores.  The size of the FreeRTOS heap is set by the
    configTOTAL_HEAP_SIZE configuration constant in FreeRTOSConfig.h. */
    taskDISABLE_INTERRUPTS();
    for( ;; ){};
}
#endif
