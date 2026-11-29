#include <stdio.h>
#include <stdlib.h>
#define B 7

typedef struct Node {
  int key;
  struct Node *next;
} Node;

Node *table[B];

int hash(int key) { return key % B; }
void init() {
  for (int i = 0; i < B; i++) {
    table[i] = NULL;
  }
}
void insert(int key) {
  int hashKey = hash(key);
  Node *trav = table[hashKey];
  while (trav) {
    if (trav->key == key)
      return;
    trav = trav->next;
  }
  Node *myNode = malloc(sizeof(struct Node));
  if (myNode == NULL) {
    printf("Memory is full");
    return;
  }
  myNode->key = key;
  myNode->next = table[hashKey];
  table[hashKey] = myNode;
}

int member(int key) {
  int hashKey = hash(key);
  Node *temp = table[hashKey];
  while (temp != NULL) {
    if (temp->key == key) {
      return 1;
    }
    temp = temp->next;
  }
  return 0;
}
int delete(int key) {
  int hashKey = hash(key);
  Node **trav = &table[hashKey];
  while (*trav != NULL) {
    if ((*trav)->key == key) {
      Node *temp = *trav;
      *trav = (*trav)->next;
      free(temp);
      return 1;
    }
    trav = &(*trav)->next;
  }
  return 0;
}
void printTable() {
  for (int i = 0; i < B; i++) {
    printf("[%d] -> ", i);
    if (table[i] == NULL) {
      printf("NULL");
    } else {
      Node *temp = table[i];
      while (temp != NULL) {
        printf("%d", temp->key);
        if (temp->next != NULL) {
          printf("->");
        }
        temp = temp->next;
      }
    }
    printf("\n");
  }
}

int main() {
  init();
  insert(15);
  insert(22);
  insert(22);
  insert(10);
  insert(8);
  insert(5);
  insert(12);
  printTable();
  printf("%d\n", member(22)); // expect 1
  printf("%d\n", member(99)); // expect 0
  printf("%d\n", delete(5));  // expect 1
  printf("%d\n", delete(99)); // expect 0
  printTable();
  return 0;
}
