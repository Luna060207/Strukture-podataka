
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define INVALID_INPUT 2
#define EMPTY_STACK 1
#define EXIT_SUCCESS 0
#define MALLOC_ERROR -1
#define FILE_OPEN_ERROR -2
#define SCANF_ERROR -3

typedef struct stackItem {
    float value;
    struct stackItem* next;
} StackItem;

typedef struct {
    StackItem* top;
} Stack;

int push(Stack* stack, float x);
int pop(Stack* stack, float* x);
void deleteStack(Stack* stack);

int main()
{
    int size = 0;
    float firstOperand = 0, secondOperand = 0, result = 0;
    char currItem[10] = { 0 };
    char postfix[MAX_LINE] = { 0 };
    char* postfixPointer = postfix;
    FILE* filePointer = NULL;
    Stack stack = { .top = NULL };

    filePointer = fopen("postfix.txt", "r");

    if (filePointer == NULL) {
        printf("Datoteka se ne može otvoriti.\n");
        return FILE_OPEN_ERROR;
    }

    if (fgets(postfix, MAX_LINE, filePointer) == NULL) {
        printf("Greška pri èitanju datoteke.\n");
        fclose(filePointer);
        return FILE_OPEN_ERROR;
    }

    fclose(filePointer);

    printf("Postfiksni izraz: %s\n", postfix);

    while (strlen(postfixPointer) > 0)
    {
        if (sscanf(postfixPointer, " %9s %n", currItem, &size) != 1) {
            printf("Greška pri èitanju izraza.\n");
            deleteStack(&stack);
            return SCANF_ERROR;
        }

        // Ako je trenutni element broj
        if (currItem[0] >= '0' && currItem[0] <= '9') {
            if (push(&stack, atof(currItem)) != EXIT_SUCCESS) {
                deleteStack(&stack);
                return MALLOC_ERROR;
            }
        }

        // Ako je trenutni element operator
        else if (currItem[0] == '+' || currItem[0] == '-' ||
            currItem[0] == '*' || currItem[0] == '/')
        {
            if (pop(&stack, &secondOperand) ||
                pop(&stack, &firstOperand)) {
                printf("Pokušaj èitanja iz praznog stoga.\n");
                deleteStack(&stack);
                return EMPTY_STACK;
            }

            if (currItem[0] == '+') {
                result = firstOperand + secondOperand;
            }

            else if (currItem[0] == '-') {
                result = firstOperand - secondOperand;
            }

            else if (currItem[0] == '*') {
                result = firstOperand * secondOperand;
            }

            else {
                if (secondOperand == 0) {
                    printf("Nije moguæe dijeliti s nulom.\n");
                    deleteStack(&stack);
                    return INVALID_INPUT;
                }

                result = firstOperand / secondOperand;
            }

            if (push(&stack, result) != EXIT_SUCCESS) {
                deleteStack(&stack);
                return MALLOC_ERROR;
            }
        }

        else {
            printf("Neispravan znak u postfiksnom izrazu.\n");
            deleteStack(&stack);
            return INVALID_INPUT;
        }

        postfixPointer += size;
    }

    if (stack.top == NULL || stack.top->next != NULL) {
        printf("Neispravan postfiksni izraz.\n");
        deleteStack(&stack);
        return INVALID_INPUT;
    }

    pop(&stack, &result);

    printf("Rezultat: %g\n", result);

    deleteStack(&stack);

    return EXIT_SUCCESS;
}

int push(Stack* stack, float x)
{
    StackItem* item = NULL;

    item = (StackItem*)malloc(sizeof(StackItem));

    if (item == NULL) {
        printf("Greška pri zauzimanju memorije!\n");
        return MALLOC_ERROR;
    }

    item->value = x;

    item->next = stack->top;
    stack->top = item;

    return EXIT_SUCCESS;
}

int pop(Stack* stack, float* x)
{
    StackItem* top = stack->top;

    if (top == NULL) {
        printf("Pokušaj èitanja iz praznog stoga.\n");
        return EMPTY_STACK;
    }

    *x = top->value;

    stack->top = top->next;

    free(top);

    return EXIT_SUCCESS;
}

void deleteStack(Stack* stack)
{
    StackItem* temp = NULL;

    while (stack->top != NULL) {
        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
}
