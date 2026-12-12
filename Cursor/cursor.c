#include <stdio.h>
#define MAX 10
typedef struct {
  int data;
  int next;
} CursorType;
typedef struct {
  CursorType elems[MAX];
  int avail;
} VHeap;
void initVirtualHeap(VHeap *vh) {
  vh->avail = MAX - 1;
  for (int i = vh->avail; i >= 0; i--) {
    vh->elems[i].next = i - 1;
    vh->elems[i].data = 0;
  }
}
int allocSpace(VHeap *vh) {
  int temp = vh->avail;
  if (vh->avail != -1) {
    vh->avail--;
  }
  return temp;
}
void insertFront(VHeap *vh, int *list, int item) {
  int availPos = allocSpace(vh);
  if (availPos != -1) {
    vh->elems[availPos].data = item;
    vh->elems[availPos].next = *list;
    *list = availPos;
  } else {
    printf("Memory is full");
  }
}
void display(VHeap vh, int list) {
  printf("{");
  while (list != -1) {
    printf("%d,", vh.elems[list].data);
    list = vh.elems[list].next;
  }
  printf("}\n");
}
int main(void) {
  VHeap vh;
  initVirtualHeap(&vh);
  int list = -1;
  int list2 = -1;
  insertFront(&vh, &list, 10);
  insertFront(&vh, &list, 9);
  insertFront(&vh, &list, 8);
  insertFront(&vh, &list2, 1);
  insertFront(&vh, &list2, 2);
  insertFront(&vh, &list2, 3);
  display(vh, list);
  display(vh, list2);

  return 0;
}
