# [BST P2] - Canteen Queue

Scenario

It's lunch break, and the canteen gives out numbered tickets. Students don't arrive in order, so the tickets are kept in a binary search tree ordered by ticket number. The student holding the smallest ticket is always served next.

Taking a ticket, printing the queue and cleaning up are already written. You write the function that serves the next student.

**Provided definitions**

typedef struct ticket {
    int number;
    char *name;
    struct ticket *left, *right;
} *TicketTree;

char *copyName(const char *s);   /* returns a malloc'd copy of s */

**Your task: serveNext**

char *serveNext(TicketTree *root);
