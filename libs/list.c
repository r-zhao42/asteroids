#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"


// MARK -- Private Helpers
bool isOutOfBounds(List *list, int index) {
  return index >= list->count || index < 0;
}

const int STARTING_LIST_CAP = 5;


List initList(size_t elemSize) {
  List list;
  list.start = calloc(STARTING_LIST_CAP, elemSize);
  list.count = 0;
  list.eSize = elemSize;
  list.cap = STARTING_LIST_CAP;
  list.lastRemovedElem = malloc(elemSize);
  /*
   * Not sure how I feel about lastRemovedElem. requires an extra malloc that
   * needs to be freed or could leak. But gurantees that there is space to store
   * the popped element Adds extra step of having to copy over, and hides the
   * usage detail that if it isn't copied over by the caller, you could lose the
   * removed element if you only store the pointer
   *
   * Keep for now
   */

  return list;
}

List *append(List *list, void *elem, size_t newElemSize) {
  if (newElemSize != list->eSize) {
    fprintf(
        stderr,
        "Incompatible element size. List eSize: %zu, new element size: %zu\n",
        list->eSize, newElemSize);
    return NULL;
  }

  if (list->count >= list->cap) {
    void *newPtr = realloc(list->start, list->count * list->eSize * 2);
    if (newPtr == NULL) {
      fprintf(stderr, "Error reallocationg\n");
      return NULL;
    }
    list->start = newPtr;
    list->cap *= 2;
  }

  void *indexPtr = list->start + (list->count++ * list->eSize);
  memcpy(indexPtr, elem, list->eSize);

  return list;
}

void *pop(List *list) {
  if (list->count <= 0) {
    fprintf(stderr, "Cannot pop from empty list\n");
    return NULL;
  }

  void *elemPtr = list->start + (--list->count * list->eSize);
  memcpy(list->lastRemovedElem, elemPtr, list->eSize);
  return list->lastRemovedElem;
}

void *uremove(List *list, int index) {
  if (index >= list->count || index < 0) {
    fprintf(stderr, "Index out of range");
    return NULL;
  }

	if (list->count <= 0) {
    fprintf(stderr, "Can't remove from empty list\n");
    return NULL;
	}

  void *elemPtr = list->start + (list->eSize * index);

  void *lastElemPtr = list->start + (list->eSize * --list->count);

  memcpy(list->lastRemovedElem, elemPtr, list->eSize);
  memcpy(elemPtr, lastElemPtr, list->eSize);
  return list->lastRemovedElem;
}

void *oremove(List *list, int index) {
  if (isOutOfBounds(list, index)) {
    fprintf(stderr, "Index out of range\n");
    return NULL;
  }

  void *elemPtr = list->start + (list->eSize * index);
  memcpy(list->lastRemovedElem, elemPtr, list->eSize);

  void *nextPtr = elemPtr + list->eSize;

  size_t remainingSize = list->eSize * (list->count - index - 1);
  memcpy(elemPtr, nextPtr, remainingSize);

  list->count--;
  return list->lastRemovedElem;
}

void *get(List *list, int index) {
  if (isOutOfBounds(list, index)) {
    fprintf(stderr, "Index out of range");
    return NULL;
  }

  return list->start + (list->eSize * index);
}

void freeList(List list) {
	free(list.start);
}

void forEachInList(List *list, void (*f)(void *)) {
	for (int i = 0; i < list->count; i++) {
		void *elemPtr = list->start + (i * list->eSize); 
		f(elemPtr);
	}
}
