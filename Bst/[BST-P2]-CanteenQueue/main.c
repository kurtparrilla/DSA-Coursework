#include "canteen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 128

static void printTickets(TicketTree root, int *first);

int main() {
  TicketTree root = NULL;
  char command[8];
  int number;
  char line[MAX_NAME];

  while (1) {
    printf("Enter command: ");
    if (scanf("%7s", command) != 1) {
      break;
    }
    if (strcmp(command, "take") == 0) {
      if (scanf("%d", &number) == 1 &&
          fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char *start = line;
        while (*start == ' ') {
          start++;
        }
        if (*start != '\0') {
          takeTicket(&root, number, start);
        }
      }
    } else if (strcmp(command, "serve") == 0) {
      char *name = serveNext(&root);
      if (name == NULL) {
        printf("    No one in line.\n");
      } else {
        printf("    Now serving: %s\n", name);
        free(name); /* main owns the name now */
      }
    } else if (strcmp(command, "queue") == 0) {
      printf("    Queue:");
      showQueue(root);
      printf("\n");
    }
  }
  freeQueue(root);
  return 0;
}

void takeTicket(TicketTree *root, int number, const char *name) {
  TicketTree *link = root;
  while (*link != NULL) {
    if (number == (*link)->number) {
      return; /* ticket already taken */
    } else if (number < (*link)->number) {
      link = &(*link)->left;
    } else {
      link = &(*link)->right;
    }
  }
  TicketTree fresh = (TicketTree)malloc(sizeof(struct ticket));
  if (fresh == NULL) {
    return;
  }
  fresh->name = copyName(name);
  if (fresh->name == NULL) {
    free(fresh);
    return;
  }
  fresh->number = number;
  fresh->left = NULL;
  fresh->right = NULL;
  *link = fresh;
}

void showQueue(TicketTree root) {
  int first = 1;
  printTickets(root, &first);
}

static void printTickets(TicketTree root, int *first) {
  if (root == NULL) {
    return;
  }
  printTickets(root->left, first);
  printf("%s %d-%s", *first ? "" : ",", root->number, root->name);
  *first = 0;
  printTickets(root->right, first);
}

void freeQueue(TicketTree root) {
  if (root == NULL) {
    return;
  }
  freeQueue(root->left);
  freeQueue(root->right);
  free(root->name);
  free(root);
}
