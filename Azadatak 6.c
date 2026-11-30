#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_VAL 10
#define MAX_VAL 100

/* ---------- common node ---------- */
typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* random integer in range [10, 100] */
static int randomValue(void) {
    return rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
}

static Node *newNode(int value) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    n->value = value;
    n->next = NULL;
    return n;
}

/* ---------- a) STACK (LIFO) ---------- */
typedef struct {
    Node *top;
} Stack;

static void stackInit(Stack *s) { s->top = NULL; }

static int stackIsEmpty(const Stack *s) { return s->top == NULL; }

static void stackPush(Stack *s) {
    int v = randomValue();
    Node *n = newNode(v);
    n->next = s->top;          /* new node points to old top */
    s->top = n;                /* new node becomes top       */
    printf("PUSH: %d\n", v);
}

static void stackPop(Stack *s) {
    if (stackIsEmpty(s)) {
        printf("Stack is empty!\n");
        return;
    }
    Node *tmp = s->top;
    printf("POP: %d\n", tmp->value);
    s->top = tmp->next;
    free(tmp);
}

static void stackPrint(const Stack *s) {
    if (stackIsEmpty(s)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack (top -> bottom): ");
    for (Node *p = s->top; p != NULL; p = p->next)
        printf("%d ", p->value);
    printf("\n");
}

static void stackFree(Stack *s) {
    while (!stackIsEmpty(s)) {
        Node *tmp = s->top;
        s->top = tmp->next;
        free(tmp);
    }
}

/* ---------- b) QUEUE (FIFO) ---------- */
typedef struct {
    Node *front;
    Node *rear;
} Queue;

static void queueInit(Queue *q) { q->front = q->rear = NULL; }

static int queueIsEmpty(const Queue *q) { return q->front == NULL; }

static void queuePush(Queue *q) {   /* enqueue */
    int v = randomValue();
    Node *n = newNode(v);
    if (queueIsEmpty(q))
        q->front = q->rear = n;
    else {
        q->rear->next = n;
        q->rear = n;
    }
    printf("PUSH (enqueue): %d\n", v);
}

static void queuePop(Queue *q) {    /* dequeue */
    if (queueIsEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    Node *tmp = q->front;
    printf("POP (dequeue): %d\n", tmp->value);
    q->front = tmp->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(tmp);
}

static void queuePrint(const Queue *q) {
    if (queueIsEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Queue (front -> rear): ");
    for (Node *p = q->front; p != NULL; p = p->next)
        printf("%d ", p->value);
    printf("\n");
}

static void queueFree(Queue *q) {
    while (!queueIsEmpty(q)) {
        Node *tmp = q->front;
        q->front = tmp->next;
        free(tmp);
    }
    q->rear = NULL;
}

/* ---------- menus ---------- */
static int readInt(void) {
    int x;
    if (scanf("%d", &x) != 1) return -1;   /* EOF or bad input */
    return x;
}

static void stackMenu(void) {
    Stack s;
    stackInit(&s);
    int choice;
    do {
        printf("\n--- STACK ---\n1) push\n2) pop\n3) print\n0) back\nChoice: ");
        choice = readInt();
        switch (choice) {
            case 1: stackPush(&s); break;
            case 2: stackPop(&s);  break;
            case 3: stackPrint(&s); break;
            case 0: case -1: break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0 && choice != -1);
    stackFree(&s);   /* free all remaining nodes */
}

static void queueMenu(void) {
    Queue q;
    queueInit(&q);
    int choice;
    do {
        printf("\n--- QUEUE ---\n1) push (enqueue)\n2) pop (dequeue)\n3) print\n0) back\nChoice: ");
        choice = readInt();
        switch (choice) {
            case 1: queuePush(&q); break;
            case 2: queuePop(&q);  break;
            case 3: queuePrint(&q); break;
            case 0: case -1: break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0 && choice != -1);
    queueFree(&q);   /* free all remaining nodes */
}

int main(void) {
    srand((unsigned)time(NULL));

    int choice;
    do {
        printf("\n=== MAIN MENU ===\n1) Stack\n2) Queue\n0) Exit\nChoice: ");
        choice = readInt();
        switch (choice) {
            case 1: stackMenu(); break;
            case 2: queueMenu(); break;
            case 0: case -1: break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0 && choice != -1);

    printf("Goodbye!\n");
    return 0;
}
