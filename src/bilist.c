#include "bilist.h"

#include <stdlib.h>
#include <assert.h>

void BiListInit(BiList *list) {
    assert(list);

    list->size = 0; /* First node is unused! */
    list->head = NULL;
    list->tail = NULL;
}

void BiListDestroy(BiList *list) {
    assert(list);

    list->size = 0;
    list->head = list->tail = NULL;
}

BiNode *BiNodeNext(BiNode *node) {
    assert(node);

    return node->next;
}

BiNode *BiNodePrev(BiNode *node) {
    assert(node);

    return node->prev;
}

bool BiListAppend(BiList *list, BiNode *node) {
    // assert(list && node);
    if (list == NULL || node == NULL)
        return false;
    return BiListInsert(list, node, NULL);
}

bool BiListInsertHead(BiList *list, BiNode *node) {
    // assert(list && node);
    if (list == NULL || node == NULL)
        return false;
    return BiListInsert(list, node, list->head);
}

bool BiListCheckNode(BiList *list, BiNode *node) {
    if (node->list != (void *)list)
        return false;

    BiNode *tempNode = list->head;
    while (tempNode) {
        if (tempNode == node)
            return true;
        tempNode = tempNode->next;
    }
    return false;
}

bool BiListInsert(BiList *list, BiNode *node, BiNode *next) {
    // assert(list && node);
    if (list == NULL || node == NULL)
        return false;

    if (list->head == NULL && next != NULL) {
        return false;
    }

    node->next = next;

    if (next) {
        node->prev = next->prev;
        if (next->prev) {
            next->prev->next = node;
        } else {  // next is head
            list->head = node;
        }
        next->prev = node;
    } else {  // append to tail
        node->prev = list->tail;
        if (list->tail) {
            list->tail->next = node;
        } else {  // list was empty
            assert(list->head == NULL);
            list->head = node;
        }
        list->tail = node;
    }
    node->list = list;
    list->size++;
    return true;
}

bool BiListRemoveNode(BiList *list, BiNode *node) {
    // assert(list && node);
    if (list == NULL || node == NULL)
        return false;

    if (!list->head) {
        return false;
    }

    if (!node->prev) {  // node is head
        assert(list->head == node);
        list->head = node->next;
        if (node->next)
            node->next->prev = NULL;
        if (list->tail == node) {
            list->tail = node->next;
            assert(list->head == NULL && list->tail == NULL);
        }
    } else if (!node->next) {  // node is tail
        assert(list->tail == node);
        list->tail = node->prev;
        if (node->prev)
            node->prev->next = NULL;
        if (list->head == node) {
            list->head = node->prev;
            assert(list->head == NULL && list->tail == NULL);
        }
    } else {  // node is in the middle
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    list->size--;
    node->list = NULL;
    node->prev = NULL;
    node->next = NULL;

    return true;
}

BiNode *BiListHead(BiList *list) {
    assert(list);
    return list->head;
}

BiNode *BiListTail(BiList *list) {
    assert(list);
    return list->tail;
}

BiNode *BiListPopHead(BiList *list) {
    assert(list);

    BiNode *node = list->head;
    if (node) {
        BiListRemoveNode(list, node);
    }

    return node;
}

BiNode *BiListPopTail(BiList *list) {
    assert(list);

    BiNode *node = list->tail;
    if (node) {
        BiListRemoveNode(list, node);
    }

    return node;
}

int BiListSize(BiList *list) {
    assert(list);

    return list->size;
}

BiList *BiNodeGetList(BiNode *node) {
    assert(node);

    return (BiList *)node->list;
}

bool BiNodeRemoveFromList(BiNode *node) {
    assert(node && node->list);
    return BiListRemoveNode((BiList *)node->list, node);
}
