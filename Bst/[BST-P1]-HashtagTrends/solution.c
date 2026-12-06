#include "hashtags.h"
#include <string.h>

TagTree *findLink(TagTree *root, const char *text) {
  while (*root != NULL) {
    int compResult = strcmp((*root)->text, text);
    if (compResult == 0) {
      return root;
    } else if (compResult > 0) {
      root = &(*root)->left;
    } else {
      root = &(*root)->right;
    }
  }
  return root;
}
