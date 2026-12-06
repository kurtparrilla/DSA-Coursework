#ifndef CANTEEN_H
#define CANTEEN_H

typedef struct ticket {
  int number;
  char *name;
  struct ticket *left, *right;
} *TicketTree;

char *copyName(const char *s);

char *serveNext(TicketTree *root);

void takeTicket(TicketTree *root, int number, const char *name);
void showQueue(TicketTree root);
void freeQueue(TicketTree root);

#endif
