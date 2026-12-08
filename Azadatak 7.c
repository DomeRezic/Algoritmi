#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ===================== Circular stack ===================== */
/* Circular doubly linked list.
 * top        -> newest element
 * top->next  -> next older element
 * top->prev  -> oldest element
 * When the stack is full, push overwrites the oldest element. */

typedef struct StackNode {
    int value;
    struct StackNode *next;
    struct StackNode *prev;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
    int capacity;
} CircularStack;

/* ===================== Priority queue ===================== */
/* Singly linked list sorted by priority (5 first, 1 last).
 * Elements with equal priority leave in the order they arrived. */

typedef struct QueueNode {
    int value;
    int priority;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
} PriorityQueue;

/* ===================== Helpers ===================== */

static int randomInRange(int min, int max)
{
    return min + rand() % (max - min + 1);
}

/* Reads one integer from a line of input.
 * Returns 1 on success, 0 on invalid input, -1 on end of input. */
static int readInt(int *out)
{
    char line[64];
    char extra;
    int c;
    size_t i = 0;

    while ((c = getchar()) != EOF && c != '\n') {
        if (i < sizeof line - 1)
            line[i++] = (char)c;
    }
    line[i] = '\0';

    if (c == EOF && i == 0)
        return -1;

    return sscanf(line, "%d %c", out, &extra) == 1;
}

/* ===================== Stack functions ===================== */

static int stackPush(CircularStack *s, int value)
{
    if (s->size == s->capacity) {
        /* Full: the oldest node becomes the new top. */
        s->top = s->top->prev;
        printf("Stack is full, overwriting the oldest element (%d).\n",
               s->top->value);
        s->top->value = value;
        return 1;
    }

    StackNode *node = malloc(sizeof *node);
    if (node == NULL)
        return 0;
    node->value = value;

    if (s->top == NULL) {
        node->next = node->prev = node;
    } else {
        node->next = s->top;
        node->prev = s->top->prev;
        s->top->prev->next = node;
        s->top->prev = node;
    }

    s->top = node;
    s->size++;
    return 1;
}

static int stackPop(CircularStack *s, int *value)
{
    if (s->top == NULL)
        return 0;

    StackNode *node = s->top;
    *value = node->value;

    if (s->size == 1) {
        s->top = NULL;
    } else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        s->top = node->next;
    }

    free(node);
    s->size--;
    return 1;
}

static void stackPrint(const CircularStack *s)
{
    if (s->top == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    printf("Stack (%d/%d), top to bottom:", s->size, s->capacity);
    const StackNode *node = s->top;
    for (int i = 0; i < s->size; i++, node = node->next)
        printf(" %d", node->value);
    printf("\n");
}

static void stackFree(CircularStack *s)
{
    int unused;
    while (stackPop(s, &unused))
        ;
}

/* ===================== Queue functions ===================== */

static int queuePush(PriorityQueue *q, int value, int priority)
{
    QueueNode *node = malloc(sizeof *node);
    if (node == NULL)
        return 0;
    node->value = value;
    node->priority = priority;

    /* Skip every node with higher or equal priority. */
    QueueNode **link = &q->head;
    while (*link != NULL && (*link)->priority >= priority)
        link = &(*link)->next;

    node->next = *link;
    *link = node;
    return 1;
}

static int queuePop(PriorityQueue *q, int *value, int *priority)
{
    if (q->head == NULL)
        return 0;

    QueueNode *node = q->head;
    *value = node->value;
    *priority = node->priority;
    q->head = node->next;
    free(node);
    return 1;
}

static void queuePrint(const PriorityQueue *q)
{
    if (q->head == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue, front to back (value[priority]):");
    for (const QueueNode *node = q->head; node != NULL; node = node->next)
        printf(" %d[%d]", node->value, node->priority);
    printf("\n");
}

static void queueFree(PriorityQueue *q)
{
    int value, priority;
    while (queuePop(q, &value, &priority))
        ;
}

/* ===================== Main ===================== */

int main(void)
{
    CircularStack stack = { NULL, 0, 0 };
    PriorityQueue queue = { NULL };
    int status, choice, value, priority;

    srand((unsigned)time(NULL));

    for (;;) {
        printf("Enter the maximum number of elements on the stack: ");
        status = readInt(&stack.capacity);
        if (status == -1)
            return EXIT_FAILURE;    /* nothing allocated yet */
        if (status == 1 && stack.capacity > 0)
            break;
        printf("Please enter a positive integer.\n");
    }

    for (;;) {
        printf("\n1) Stack push   2) Stack pop   3) Stack print\n"
               "4) Queue push   5) Queue pop   6) Queue print\n"
               "0) Exit\n"
               "Choice: ");

        status = readInt(&choice);
        if (status == -1 || (status == 1 && choice == 0))
            break;
        if (status == 0)
            choice = -1;

        switch (choice) {
        case 1:
            value = randomInRange(10, 100);
            if (stackPush(&stack, value))
                printf("Pushed %d onto the stack.\n", value);
            else
                printf("Memory allocation failed.\n");
            break;
        case 2:
            if (stackPop(&stack, &value))
                printf("Popped %d from the stack.\n", value);
            else
                printf("Stack is empty.\n");
            break;
        case 3:
            stackPrint(&stack);
            break;
        case 4:
            value = randomInRange(10, 100);
            priority = randomInRange(1, 5);
            if (queuePush(&queue, value, priority))
                printf("Added %d with priority %d.\n", value, priority);
            else
                printf("Memory allocation failed.\n");
            break;
        case 5:
            if (queuePop(&queue, &value, &priority))
                printf("Removed %d (priority %d).\n", value, priority);
            else
                printf("Queue is empty.\n");
            break;
        case 6:
            queuePrint(&queue);
            break;
        default:
            printf("Invalid choice.\n");
        }
    }

    stackFree(&stack);
    queueFree(&queue);
    printf("\nMemory freed. Goodbye.\n");
    return EXIT_SUCCESS;
}
