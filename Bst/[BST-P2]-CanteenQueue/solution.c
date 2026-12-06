#include "canteen.h"
#include <stdlib.h>

char *serveNext(TicketTree *root) {
  if (*root == NULL) {
    return NULL;
  }
  while ((*root)->left != NULL) {
    root = &(*root)->left;
  }
  char *s = copyName((*root)->name);
  TicketTree temp = (*root);
  *root = (*root)->right;
  free(temp);
  return s;
}
