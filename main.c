#include <string.h>
#include "list.h"

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s -f <inputfile>\n", prog);
}

int main(int argc, char **argv) {
    if (argc != 3 || strcmp(argv[1], "-f") != 0) {
        usage(argv[0]);
        return 1;
    }

    const char *filename = argv[2];
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    struct Node *head = NULL;
    struct Node *tail = NULL;

    char tag;
    int value;

    /* File format: one item per line, e.g.
       O 1
       O 2
       N 3
       N 4
    */
    while (fscanf(fp, " %c %d", &tag, &value) == 2) {
        struct Node *node = malloc(sizeof *node);
        if (!node) {
            perror("malloc");
            free_list(head);
            fclose(fp);
            return 1;
        }
        node->age = (tag == 'O') ? OLD : NEW;
        node->value = value;
        node->next = NULL;

        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    fclose(fp);

    struct Node *reordered = reorder(head);

    print_list(reordered);
    free_list(reordered);

    return 0;
}
