#ifndef list_ssi_H__
#define list_ssi_H__

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct biNode {
    struct biNode  *next;
    struct biNode  *prev;
    void           *list;
} BiNode;

typedef struct {
    BiNode *head;
    BiNode *tail;
    int size;
} BiList;

void BiListInit(BiList *list);

void BiListDestroy(BiList *list);

BiNode *BiNodeNext(BiNode *node);

BiNode *BiNodePrev(BiNode *node);

bool BiListAppend(BiList *list, BiNode *node);

bool BiListInsertHead(BiList *list, BiNode *node);

bool BiListInsert(BiList *list, BiNode *node, BiNode *next);

bool BiListRemoveNode(BiList *list, BiNode *node);

BiNode *BiListHead(BiList *list);

BiNode *BiListTail(BiList *list);

BiNode *BiListPopHead(BiList *list);

BiNode *BiListPopTail(BiList *list);

int BiListSize(BiList *list);

BiList *BiNodeGetList(BiNode *node);

bool BiNodeRemoveFromList(BiNode *node);

bool BiListCheckNode(BiList *list, BiNode *node);

#ifdef __cplusplus
}
#endif

#endif /*list_ssi_H__*/
