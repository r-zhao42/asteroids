#include <stdlib.h>

#ifndef LIST_H
#define LIST_H

typedef struct {
  void *start;
  void *lastRemovedElem;
  int count;
  int cap;
  size_t eSize;
} List;

/*
 * initializes a dynamic list where each element has size equal to elemSize. Returns
 * copy of struct
 */
List initList(size_t elemSize);

/*
 * Appends item to the list
 * Take a pointer to the element caller wants to append.
 * newElemSize is used to check if it is a valid size for the array
 */
List *append(List *list, void *elem, size_t newElemSize);

// Returns ptr to popped element, need to cast into appropriate type to access
// by caller. Caller should copy value into a separate variable, function makes
// no gurantees about reusing the space
void *pop(List *list);

// Unordered remove at index
// Constant time removal that doesn't gurantee the order of the list after
// removing
void *uremove(List *list, int index);

// Ordered remove
// Removes value at index if index is within bounds of the array.
// Shifts array in order to fill gap, so worst case runtime is O(n)
void *oremove(List *list, int index);

// Inserts element at index in list if elemSize matches size of the elements in
// list Returns pointer to inserted element if successful, NULL if unsuccessful
// void *insert(List *list, void *elemPtr, int index, size_t elemSize ) {
// }
void *get(List *list, int index);

// For each element in the list, applies function f
// to the element
void forEachInList(List *list, void (*f)(void *));

// Frees dynamic list
void freeList(List list);
#endif
