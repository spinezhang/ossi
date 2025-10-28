#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdatomic.h>
#include <assert.h>
#include <stdbool.h>

#include "mutex_ssi.h"
#include "memory_ssi.h"
#include "thread_ssi.h"
#include "bilist.h"

#ifdef __LINUX__
#define THREAD_COUNT 500
#define OPS_PER_THREAD 5000
#elif defined (__FREERTOS__)
#define THREAD_COUNT 10
#define OPS_PER_THREAD 20
#else
#define THREAD_COUNT 20
#define OPS_PER_THREAD 20
#endif

typedef struct MyNode {
    BiNode node;
    uint64_t value;
    int     isFree;
} MyNode;

typedef struct NodeSet {
    MyNode **nodes;
    size_t capacity;
    size_t count;
    size_t total;
} NodeSet;

MutexId lock;

void NodeSetInit(NodeSet *set, size_t capacity) {
    set->nodes = malloc(capacity * sizeof(MyNode *));
    set->capacity = capacity;
    set->count = 0;
    set->total = 0;
}

MyNode *NodeSetRemove(NodeSet *set) {
    if (set->count == 0) {
        return NULL;
    }
    MyNode *node;
    while(true) {
        unsigned int seed;
        size_t index = rand_r(&seed) % set->count;
        node = set->nodes[index];
        if (!node->isFree) {
            set->nodes[index] = set->nodes[--set->count];
            node->isFree = true; // Mark the node as not free
            break;
        }
    }
    return node;
}

NodeSet insertSets;
NodeSet appendSets;

BiList list;

static void insertNode(NodeSet *sets, bool append) {
    for (size_t i = 0; i < sets->capacity; ++i) {
        LOCK(&lock);
        if (sets->count < sets->capacity && sets->total < sets->capacity) {
            MyNode *node = (MyNode *)MemAlloc(sizeof(MyNode));
            if (NULL == node) {
                printf("MemAlloc failed\n");
                UNLOCK(&lock);
                continue;
            }
            unsigned int seed;
            node->value = ((uint64_t)rand_r(&seed) << 32);
            sets->nodes[sets->count++] = node;
            node->isFree = 0;
            sets->total++;
            bool result;
            if (append)
                result = BiListAppend(&list, (BiNode *)node);
            else
                result = BiListInsertHead(&list, (BiNode *)node);
            if (!result) {
                fprintf(stderr, "InsertHead failed\n");
            }
            UNLOCK(&lock);
        } else {
            UNLOCK(&lock);
            return;
        }
    }
}

void insertHeadThread(void *arg) {
    insertNode(&insertSets, false);
    printf("insert thread %ld done\n", (int64_t)arg);
}

void appendThread(void *arg) {
    insertNode(&appendSets, true);
    printf("append thread %ld done\n", (int64_t)arg);
}

static void removeNode(NodeSet *sets) {
    while (1) {
        LOCK(&lock);
        MyNode *node = NodeSetRemove(sets);
        if (node == NULL) {
            if (BiListSize(&list) == 0){
                UNLOCK(&lock);
                return;
            }
            UNLOCK(&lock);
            ThreadSleep(1000);
            continue;
        }
        if (BiListRemoveNode(&list, (BiNode *)node)) {
            // printf("free node:0x%lx\n", node);
            MemFree(node);
        }
        UNLOCK(&lock);
    }
}

void removeInsertedThread(void *arg) {
    removeNode(&insertSets);
    printf("remove insert thread %ld done\n", (int64_t)arg);
}

void removeAppendedThread(void *arg) {
    removeNode(&appendSets);
    printf("remove append thread %ld done\n", (int64_t)arg);
}

int main(void) {
	#ifdef __FREERTOS__
	extern void BoardInit(void);
	BoardInit();
	#endif

    srand(time(NULL));
    MutexInit(&lock);
    BiListInit(&list);

    NodeSetInit(&insertSets, THREAD_COUNT * OPS_PER_THREAD);
    NodeSetInit(&appendSets, THREAD_COUNT * OPS_PER_THREAD);

    for (int i = 0; i < THREAD_COUNT; ++i) {
        (void)ThreadCreate("insertThread", insertHeadThread, 0, 7, (void *)(intptr_t)i);
        (void)ThreadCreate("appendThread", appendThread, 0, 7, (void *)(intptr_t)i);
        (void)ThreadCreate("removeInsThread", removeInsertedThread, 0, 8, (void *)(intptr_t)i);
        (void)ThreadCreate("removeAppThread", removeAppendedThread, 0, 8, (void *)(intptr_t)i);
    }

    #ifdef __FREERTOS__
	OsKernelStart();
	exit(1);
    #else
    ThreadSleep(1000);
    int size;
    do {
        ThreadSleep(100);
        size = BiListSize(&list);
        printf("[Monitor] List size: %d, insert total:%zu, append total:%zu\n", size, insertSets.total, appendSets.total);
    } while (size);
    #endif
}
