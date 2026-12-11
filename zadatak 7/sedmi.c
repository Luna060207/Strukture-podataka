
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 50
#define STACK_EMPTY 1
#define SUCCESS 0
#define MEMORY_ERROR -1
#define INPUT_ERROR -2

typedef struct Directory* DirPtr;
typedef struct Directory {
    char name[MAX_LENGTH];
    DirPtr child;
    DirPtr sibling;
} Directory;

typedef struct Stack* StackPtr;
typedef struct Stack {
    DirPtr current;
    StackPtr next;
} Stack;

DirPtr createDir(char*);
int insertDir(DirPtr, DirPtr);
int pushDir(StackPtr, DirPtr);
int popDir(StackPtr);
int goToDir(StackPtr, char*);
void showDir(DirPtr, int);
void freeDirs(DirPtr);
void freeStack(StackPtr);

int main()
{
    char choice = 0;
    char name[MAX_LENGTH];

    Directory rootHead = { "", NULL, NULL };
    Stack stackHead = { NULL, NULL };

    DirPtr root = createDir("C:");

    if (root == NULL)
        return MEMORY_ERROR;

    rootHead.sibling = root;

    if (pushDir(&stackHead, root) != SUCCESS) {
        free(root);
        return MEMORY_ERROR;
    }

    printf("1 - md (make directory)\n");
    printf("2 - cd (change directory)\n");
    printf("3 - cd.. (parent directory)\n");
    printf("4 - dir (show directory content)\n");
    printf("5 - exit\n");

    do {
        printf("\nEnter command: ");

        if (scanf(" %c", &choice) != 1) {
            freeDirs(&rootHead);
            freeStack(&stackHead);
            return INPUT_ERROR;
        }

        switch (choice) {

        case '1':
        {
            printf("md ");
            if (scanf("%49s", name) != 1)
                break;

            DirPtr newDir = createDir(name);

            if (newDir == NULL) {
                printf("Memory allocation error!\n");
                break;
            }

            insertDir(stackHead.next->current, newDir);
            printf("Directory %s created.\n", name);
            break;
        }

        case '2':
            printf("cd ");
            if (scanf("%49s", name) != 1)
                break;

            goToDir(&stackHead, name);
            break;

        case '3':
            if (stackHead.next == NULL ||
                stackHead.next->next == NULL) {
                printf("You are already in the root directory.\n");
            }
            else {
                popDir(&stackHead);
                printf("Returned to parent directory.\n");
            }
            break;

        case '4':
            printf("\nContents of directory %s:\n",
                stackHead.next->current->name);

            showDir(stackHead.next->current, 0);
            break;

        case '5':
            printf("\nEnd of program.\n");
            break;

        default:
            printf("Wrong command!\n");
            break;
        }

    } while (choice != '5');

    freeDirs(&rootHead);
    freeStack(&stackHead);

    return SUCCESS;
}

DirPtr createDir(char* name)
{
    DirPtr newDir = (DirPtr)malloc(sizeof(Directory));

    if (newDir == NULL)
        return NULL;

    strcpy(newDir->name, name);
    newDir->child = NULL;
    newDir->sibling = NULL;

    return newDir;
}

int insertDir(DirPtr parent, DirPtr newDir)
{
    newDir->sibling = parent->child;
    parent->child = newDir;

    return SUCCESS;
}

int pushDir(StackPtr head, DirPtr directory)
{
    StackPtr newNode = (StackPtr)malloc(sizeof(Stack));

    if (newNode == NULL)
        return MEMORY_ERROR;

    newNode->current = directory;
    newNode->next = head->next;
    head->next = newNode;

    return SUCCESS;
}

int popDir(StackPtr head)
{
    StackPtr temp = NULL;

    if (head->next == NULL)
        return STACK_EMPTY;

    temp = head->next;
    head->next = temp->next;

    free(temp);

    return SUCCESS;
}

int goToDir(StackPtr head, char* name)
{
    DirPtr temp = head->next->current->child;

    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            if (pushDir(head, temp) == MEMORY_ERROR) {
                printf("Memory allocation error!\n");
                return MEMORY_ERROR;
            }

            printf("Current directory is now %s.\n", name);
            return SUCCESS;
        }

        temp = temp->sibling;
    }

    printf("Directory does not exist.\n");

    return SUCCESS;
}

void showDir(DirPtr current, int level)
{
    int i;
    DirPtr temp = current->child;

    while (temp != NULL) {

        for (i = 0; i < level; i++)
            printf("  ");

        printf("%s\n", temp->name);

        showDir(temp, level + 1);

        temp = temp->sibling;
    }
}

void freeDirs(DirPtr head)
{
    DirPtr temp = head->sibling;
    DirPtr next;

    while (temp != NULL) {
        next = temp->sibling;

        freeDirs(temp);
        free(temp);

        temp = next;
    }

    head->sibling = NULL;
}

void freeStack(StackPtr head)
{
    StackPtr temp;

    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }
}
