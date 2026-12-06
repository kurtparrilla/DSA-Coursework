#ifndef HASHTAGS_H
#define HASHTAGS_H

typedef struct tag {
  char *text;
  int count;
  struct tag *left, *right;
} *TagTree;

char *copyName(const char *s);

/* Return the address of the link that holds text, or the address of  */
/* the NULL link where text would be inserted. Iterative. Never NULL.  */
TagTree *findLink(TagTree *root, const char *text);

void postTag(TagTree *root, const char *text);
void showTrends(TagTree root);
void freeTags(TagTree root);

#endif
