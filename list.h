#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>

typedef enum {
    OLD = 0,
    NEW = 1
} age_t;

struct Node {
    age_t age;
    int   value;
    struct Node *next;
};

struct Node* reorder(struct Node *head);
void print_list(struct Node *head);
void free_list(struct Node *head);

#endif
