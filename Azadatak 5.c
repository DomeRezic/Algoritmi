#include <stdio.h>
#include <stdlib.h>

/* ---------- Data structure ---------- */
typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* ---------- Function declarations ---------- */
Node *create_node(int value);
void append(Node **head, Node **tail, int value);
int is_sorted_input(int previous, int current);
Node *read_list(const char *name);
Node *list_union(const Node *a, const Node *b);
Node *list_intersection(const Node *a, const Node *b);
void print_list(const char *label, const Node *head);
void free_list(Node *head);

/* ---------- main ---------- */
int main(void)
{
    Node *l1 = read_list("L1");
    Node *l2 = read_list("L2");

    Node *uni = list_union(l1, l2);
    Node *inter = list_intersection(l1, l2);

    print_list("L1", l1);
    print_list("L2", l2);
    print_list("L1 U L2 (union)", uni);
    print_list("L1 n L2 (intersection)", inter);

    /* free all allocated memory */
    free_list(l1);
    free_list(l2);
    free_list(uni);
    free_list(inter);

    return 0;
}

/* ---------- Function definitions ---------- */

/* Allocates a new node holding the given value. */
Node *create_node(int value)
{
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    n->value = value;
    n->next = NULL;
    return n;
}

/* Appends a value to the end of a list in O(1) using a tail pointer. */
void append(Node **head, Node **tail, int value)
{
    Node *n = create_node(value);
    if (*head == NULL) {
        *head = n;
        *tail = n;
    } else {
        (*tail)->next = n;
        *tail = n;
    }
}

/* Returns 1 if current keeps the ascending order, 0 otherwise. */
int is_sorted_input(int previous, int current)
{
    return current >= previous;
}

/* Reads a sorted list from the keyboard. Ends when the user enters 0 elements
   or the requested count; re-asks for a value if the order is broken. */
Node *read_list(const char *name)
{
    Node *head = NULL, *tail = NULL;
    int count, i, value, previous = 0;

    printf("Enter number of elements for %s: ", name);
    if (scanf("%d", &count) != 1 || count < 0) {
        count = 0;
    }

    for (i = 0; i < count; i++) {
        for (;;) {
            printf("  %s[%d] (ascending order): ", name, i + 1);
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "Invalid input.\n");
                return head;
            }
            if (i == 0 || is_sorted_input(previous, value)) {
                break;
            }
            printf("  Value must be >= %d, the list must be sorted.\n", previous);
        }
        append(&head, &tail, value);
        previous = value;
    }
    return head;
}

/* Builds a new list containing every value present in a or b (no duplicates). */
Node *list_union(const Node *a, const Node *b)
{
    Node *head = NULL, *tail = NULL;
    int have_last = 0, last = 0, v;

    while (a != NULL || b != NULL) {
        if (b == NULL || (a != NULL && a->value < b->value)) {
            v = a->value;
            a = a->next;
        } else if (a == NULL || b->value < a->value) {
            v = b->value;
            b = b->next;
        } else { /* equal values: take one, advance both */
            v = a->value;
            a = a->next;
            b = b->next;
        }
        if (!have_last || v != last) {
            append(&head, &tail, v);
            last = v;
            have_last = 1;
        }
    }
    return head;
}

/* Builds a new list containing every value present in both a and b (no duplicates). */
Node *list_intersection(const Node *a, const Node *b)
{
    Node *head = NULL, *tail = NULL;
    int have_last = 0, last = 0;

    while (a != NULL && b != NULL) {
        if (a->value < b->value) {
            a = a->next;
        } else if (b->value < a->value) {
            b = b->next;
        } else {
            if (!have_last || a->value != last) {
                append(&head, &tail, a->value);
                last = a->value;
                have_last = 1;
            }
            a = a->next;
            b = b->next;
        }
    }
    return head;
}

/* Prints a list in the form: label: { 1, 2, 3 } */
void print_list(const char *label, const Node *head)
{
    printf("%s: { ", label);
    while (head != NULL) {
        printf("%d", head->value);
        if (head->next != NULL) {
            printf(", ");
        }
        head = head->next;
    }
    printf(" }\n");
}

/* Frees every node of a list. */
void free_list(Node *head)
{
    Node *tmp;
    while (head != NULL) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}
