#include "list.h"

/*
 * Reorder:
 *  - Split list into all OLD nodes followed by all NEW nodes
 *  - Reverse the NEW list
 *  - Merge by alternating OLD, NEW, OLD, NEW, ...
 */
static struct Node* split_new(struct Node **head);
static struct Node* reverse(struct Node *head);
static struct Node* merge(struct Node *old_head, struct Node *new_head);

struct Node* reorder(struct Node *head) {
    struct Node *new_head = split_new(&head);
    new_head = reverse(new_head);
    return merge(head, new_head);
}

/*
 * BUGGY FUNCTION: split_new
 *
 * It walks past all OLD nodes and returns the first NEW node.
 * It also tries to cut the list so that:
 *   [OLD...OLD][NEW...NEW]
 * becomes
 *   [OLD...OLD]   and   [NEW...NEW]
 *
 * There is a logic error that can lead to dereferencing a NULL pointer
 * for some inputs (e.g., when the first node is NEW or the list is empty).
 */
static struct Node* split_new(struct Node **head) {
    struct Node *prev = NULL;
    struct Node *it   = *head;

    /* walk past all OLD nodes */
    while (it && it->age == OLD) {
        prev = it;
        it   = it->next;
    }

    /* ❌ BUG: blindly dereferences prev, assuming we saw an OLD node */
    prev->next = NULL;

    /* if the first node was NEW, detach original head */
    if (it == *head) {
        *head = NULL;
    }

    /* 'it' is the first NEW node (or NULL) */
    return it;
}

static struct Node* reverse(struct Node *head) {
    struct Node *prev = NULL;
    while (head) {
        struct Node *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

static struct Node* merge(struct Node *old_head, struct Node *new_head) {
    struct Node dummy = {0};
    struct Node *tail = &dummy;

    while (old_head && new_head) {
        tail->next = old_head;
        old_head = old_head->next;
        tail = tail->next;

        tail->next = new_head;
        new_head = new_head->next;
        tail = tail->next;
    }

    if (old_head) {
        tail->next = old_head;
    } else {
        tail->next = new_head;
    }

    return dummy.next;
}

void print_list(struct Node *head) {
    while (head) {
        printf("%c %d\n",
               head->age == OLD ? 'O' : 'N',
               head->value);
        head = head->next;
    }
}

void free_list(struct Node *head) {
    while (head) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}
