#include "hashtags.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG 128

static void printTags(TagTree root, int *first);

int main() {
  TagTree root = NULL;
  char command[8];
  char line[MAX_TAG];

  while (1) {
    printf("Enter command: ");
    if (scanf("%7s", command) != 1) {
      break;
    }
    if (strcmp(command, "post") == 0 || strcmp(command, "count") == 0) {
      if (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char *start = line;
        while (*start == ' ') {
          start++;
        }
        if (*start == '\0') {
          continue;
        }
        if (command[0] == 'p') {
          postTag(&root, start);
        } else {
          TagTree *link = findLink(&root, start);
          printf("    #%s: %d\n", start, *link == NULL ? 0 : (*link)->count);
        }
      }
    } else if (strcmp(command, "show") == 0) {
      printf("    Trending:");
      showTrends(root);
      printf("\n");
    }
  }
  freeTags(root);
  return 0;
}

void postTag(TagTree *root, const char *text) {
  TagTree *link = findLink(root, text);
  if (*link != NULL) {
    (*link)->count++;
    return;
  }
  TagTree fresh = (TagTree)malloc(sizeof(struct tag));
  if (fresh == NULL) {
    return;
  }
  fresh->text = copyName(text);
  if (fresh->text == NULL) {
    free(fresh);
    return;
  }
  fresh->count = 1;
  fresh->left = NULL;
  fresh->right = NULL;
  *link = fresh;
}

void showTrends(TagTree root) {
  int first = 1;
  printTags(root, &first);
}

static void printTags(TagTree root, int *first) {
  if (root == NULL) {
    return;
  }
  printTags(root->left, first);
  printf("%s #%s[%d]", *first ? "" : ",", root->text, root->count);
  *first = 0;
  printTags(root->right, first);
}

void freeTags(TagTree root) {
  if (root == NULL) {
    return;
  }
  freeTags(root->left);
  freeTags(root->right);
  free(root->text);
  free(root);
}
