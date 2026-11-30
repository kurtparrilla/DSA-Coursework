#include <stdio.h>

#define B 7
#define EMPTY -1
#define DELETED -2 // assumes keys are non-negative

int table[B];

int hash(int key) { return key % B; }
void init() {
  for (int i = 0; i < B; i++) {
    table[i] = EMPTY;
  }
}
// return 1 if inserted, 0 if duplicate or table full
int insert(int key) {
  int hashKey = hash(key);
  int i = hashKey;
  int count = 0;
  int first_tombstone = -3;
  while (count < B) {
    // Finding the duplicate
    if (table[i] == key)
      return 0;
    if (table[i] == DELETED && first_tombstone == -3) {
      first_tombstone = i;
    }
    if (table[i] == EMPTY) {
      if (first_tombstone != -3) {
        table[first_tombstone] = key;
      } else if (first_tombstone == -3) {
        table[i] = key;
      }
      return 1;
    }
    i = (i + 1) % B;
    count++;
  }
  if (first_tombstone != -3) {
    table[first_tombstone] = key;
    return 1;
  }
  return 0;
}
// return 1 if found, 0 if not
int member(int key) {
  int count = 0;
  int hashKey = hash(key);
  while (count < B) {
    if (table[hashKey] == key)
      return 1;
    if (table[hashKey] == EMPTY)
      return 0;
    hashKey = (hashKey + 1) % B;
    count++;
  }
  return 0;
}
// return 1 if removed, 0 if not found
int removeKey(int key) {
  int hashKey = hash(key);
  int count = 0;
  while (count < B) {
    if (table[hashKey] == key) {
      table[hashKey] = DELETED;
      return 1;
    }
    if (table[hashKey] == EMPTY)
      return 0;
    hashKey = (hashKey + 1) % B;
    count++;
  }
  return 0;
}
void printTable() {
  for (int i = 0; i < B; i++) {
    printf("[%d]: %d\n", i, table[i]);
  }
}

int main() {
  init();
  insert(15);
  insert(22);
  insert(10);
  insert(8);
  insert(5);
  insert(12);
  insert(7);
  printTable();
  printf("%d\n", member(8));      // expect 1
  printf("%d\n", removeKey(22));  // expect 1
  printf("%d\n", removeKey(333)); // expect 0
  printf("%d\n", member(8));      // expect 1  (tombstone test!)
  printTable();

  return 0;
}
