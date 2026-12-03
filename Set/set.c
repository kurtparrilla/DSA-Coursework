#include <stdio.h>

typedef unsigned char SET;

SET set_union(SET A, SET B) { return A | B; }
SET set_intersection(SET A, SET B) { return A & B; }
SET set_difference(SET A, SET B) { return A & ~B; }

SET set_insert(SET A, int x) { return A | (1 << x); }
SET set_delete(SET A, int x) { return A & ~(1 << x); }
int set_member(SET A, int x) { return !!(A & (1 << x)); }

int main(void) {
  SET A = 0, B = 0;
  A = set_insert(A, 1);
  A = set_insert(A, 3);
  B = set_insert(B, 0);
  B = set_insert(B, 1);
  B = set_insert(B, 2);
  printf("%d %d %d\n", set_union(A, B), set_intersection(A, B),
         set_difference(A, B));
  printf("%d %d\n", set_member(A, 3), set_member(B, 3));
  return 0;
}
/*





*/
