/*
 * Postfix expression evaluator.
 * Reads a postfix expression from a text file and evaluates it using a
 * stack implemented as a singly linked list.
 *
 * Tokens must be separated by whitespace, e.g.:  5 1 2 + 4 * + 3 -
 * Supported operators: + - * / ^   (operands may be integers or decimals,
 * and may be negative, e.g. -3 or 2.5)
 *
 * Usage: ./postfix [file]     (default file: postfix.txt)
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define TOKEN_MAX 64

typedef struct Node {
    double value;
    struct Node *next;
} Node;

/* Push a value on top of the stack. Returns 0 on success, -1 on failure. */
static int push(Node **top, double value)
{
    Node *n = malloc(sizeof *n);
    if (n == NULL)
        return -1;
    n->value = value;
    n->next = *top;
    *top = n;
    return 0;
}

/* Pop the top value into *out. Returns 0 on success, -1 if stack is empty. */
static int pop(Node **top, double *out)
{
    Node *n = *top;
    if (n == NULL)
        return -1;
    *out = n->value;
    *top = n->next;
    free(n);
    return 0;
}

/* Free every node still on the stack. */
static void free_stack(Node **top)
{
    Node *n = *top;
    while (n != NULL) {
        Node *next = n->next;
        free(n);
        n = next;
    }
    *top = NULL;
}

/* Apply binary operator op to a (left) and b (right). Returns 0 on success. */
static int apply(char op, double a, double b, double *res)
{
    switch (op) {
    case '+': *res = a + b; return 0;
    case '-': *res = a - b; return 0;
    case '*': *res = a * b; return 0;
    case '/':
        if (b == 0.0) {
            fprintf(stderr, "Error: division by zero.\n");
            return -1;
        }
        *res = a / b;
        return 0;
    case '^': *res = pow(a, b); return 0;
    default:
        fprintf(stderr, "Error: unknown operator '%c'.\n", op);
        return -1;
    }
}

int main(int argc, char *argv[])
{
    const char *path = (argc > 1) ? argv[1] : "postfix.txt";
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        perror(path);
        return EXIT_FAILURE;
    }

    Node *stack = NULL;
    char token[TOKEN_MAX];
    int status = EXIT_SUCCESS;
    int count = 0;

    while (fscanf(fp, "%63s", token) == 1) {
        char *end;
        double num = strtod(token, &end);
        count++;

        if (end != token && *end == '\0') {
            /* Token is a number. */
            if (push(&stack, num) != 0) {
                fprintf(stderr, "Error: out of memory.\n");
                status = EXIT_FAILURE;
                break;
            }
        } else if (token[1] == '\0') {
            /* Token is a single-character operator. */
            double a, b, res;
            if (pop(&stack, &b) != 0 || pop(&stack, &a) != 0) {
                fprintf(stderr, "Error: not enough operands for '%s'.\n", token);
                status = EXIT_FAILURE;
                break;
            }
            if (apply(token[0], a, b, &res) != 0 || push(&stack, res) != 0) {
                status = EXIT_FAILURE;
                break;
            }
        } else {
            fprintf(stderr, "Error: invalid token '%s'.\n", token);
            status = EXIT_FAILURE;
            break;
        }
    }

    fclose(fp);

    if (status == EXIT_SUCCESS) {
        double result;
        if (count == 0) {
            fprintf(stderr, "Error: the file contains no expression.\n");
            status = EXIT_FAILURE;
        } else if (pop(&stack, &result) != 0) {
            fprintf(stderr, "Error: stack is empty.\n");
            status = EXIT_FAILURE;
        } else if (stack != NULL) {
            fprintf(stderr, "Error: malformed expression (too many operands).\n");
            status = EXIT_FAILURE;
        } else {
            printf("Result: %g\n", result);
        }
    }

    free_stack(&stack);   /* always release whatever is left */
    return status;
}
