#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

#define MALLOC_ERROR -1

struct treeNode;
typedef struct treeNode* TreePosition;

typedef struct treeNode {
    int data;
    TreePosition left;
    TreePosition right;
} TreeNode;

struct queueNode;
typedef struct queueNode* QueuePosition;

typedef struct queueNode {
    TreePosition treeNode;
    QueuePosition next;
} QueueNode;

QueuePosition rear = NULL;

TreePosition insert(int x, TreePosition root);
TreePosition search(int x, TreePosition root);

int printPreorder(TreePosition root, int level);
int printInorder(TreePosition root, int level);
int printPostorder(TreePosition root, int level);

QueuePosition enqueue(TreePosition levelItem);
TreePosition dequeue();
int printLevelorder(TreePosition root);

TreePosition findMin(TreePosition root);
TreePosition deleteElement(TreePosition root, int x);
int deleteTree(TreePosition root);

int main()
{
    TreePosition root = NULL;

   
    root = insert(4, root);
    root = insert(9, root);
    root = insert(2, root);
    root = insert(10, root);
    root = insert(6, root);
    root = insert(3, root);
    root = insert(1, root);
    root = insert(5, root);
    root = insert(7, root);

   
    search(6, root);
    search(11, root);

   
    printf("Preorder ispis:\n");
    printPreorder(root, 0);

    printf("Inorder ispis:\n");
    printInorder(root, 0);

    printf("Postorder ispis:\n");
    printPostorder(root, 0);

    printf("Levelorder ispis:\n");
    printLevelorder(root);

   
    root = deleteElement(root, 7);
    root = deleteElement(root, 6);

    printf("Preorder ispis nakon brisanja:\n");
    printPreorder(root, 0);

    
    deleteTree(root);
    root = NULL;

    return EXIT_SUCCESS;
}



TreePosition insert(int x, TreePosition root)
{
    if (root == NULL)
    {
        root = (TreePosition)malloc(sizeof(TreeNode));

        if (root == NULL) {
            printf("Greska pri alokaciji memorije.\n");
            return NULL;
        }

        root->data = x;
        root->left = NULL;
        root->right = NULL;
    }

    
    else if (x < root->data)
        root->left = insert(x, root->left);

    
    else if (x > root->data)
        root->right = insert(x, root->right);

    return root;
}



TreePosition search(int x, TreePosition root)
{
    if (root == NULL) {
        printf("%d nije pronadjen.\n", x);
        return NULL;
    }

    if (x < root->data)
        return search(x, root->left);

    else if (x > root->data)
        return search(x, root->right);

    printf("%d je pronadjen!\n", x);
    return root;
}


int printPreorder(TreePosition root, int level)
{
    int i = 0;

    if (root == NULL) return EXIT_SUCCESS;

    for (i = 0; i < level; i++)
        printf("   ");

    printf("%d\n", root->data);

    printPreorder(root->left, level + 1);
    printPreorder(root->right, level + 1);

    return EXIT_SUCCESS;
}



int printInorder(TreePosition root, int level)
{
    int i = 0;

    if (root == NULL) return EXIT_SUCCESS;

    printInorder(root->left, level + 1);

    for (i = 0; i < level; i++)
        printf("   ");

    printf("%d\n", root->data);

    printInorder(root->right, level + 1);

    return EXIT_SUCCESS;
}


int printPostorder(TreePosition root, int level)
{
    int i = 0;

    if (root == NULL) return EXIT_SUCCESS;

    printPostorder(root->left, level + 1);
    printPostorder(root->right, level + 1);

    for (i = 0; i < level; i++)
        printf("   ");

    printf("%d\n", root->data);

    return EXIT_SUCCESS;
}



QueuePosition enqueue(TreePosition treeNode)
{
    QueuePosition queueNode;

    queueNode = (QueuePosition)malloc(sizeof(QueueNode));

    if (queueNode == NULL) {
        printf("Greska pri alokaciji memorije.\n");
        return NULL;
    }

    queueNode->treeNode = treeNode;

    if (rear == NULL) {
        queueNode->next = queueNode;
        return queueNode;
    }

    
    queueNode->next = rear->next;
    rear->next = queueNode;

    return queueNode;
}



TreePosition dequeue()
{
    if (rear == NULL)
        return NULL;

    TreePosition levelItem;

    if (rear == rear->next) {
        levelItem = rear->treeNode;
        free(rear);
        rear = NULL;
    }
    else {
        
        QueuePosition front = rear->next;

        levelItem = front->treeNode;
        rear->next = front->next;

        free(front);
    }

    return levelItem;
}


int printLevelorder(TreePosition root)
{
    if (root == NULL)
        return EXIT_SUCCESS;

    rear = enqueue(root);

    if (rear == NULL)
        return MALLOC_ERROR;

    while (rear != NULL) {
        TreePosition treeNode = dequeue();

        printf("%d ", treeNode->data);

        if (treeNode->left != NULL) {
            rear = enqueue(treeNode->left);
            if (rear == NULL) return MALLOC_ERROR;
        }

        if (treeNode->right != NULL) {
            rear = enqueue(treeNode->right);
            if (rear == NULL) return MALLOC_ERROR;
        }
    }

    printf("\n");

    return EXIT_SUCCESS;
}

TreePosition findMin(TreePosition root)
{
    if (root->left == NULL)
        return root;

    return findMin(root->left);
}

TreePosition deleteElement(TreePosition root, int x)
{
    if (root == NULL) {
        printf("Element nije pronadjen.\n");
        return NULL;
    }

    if (x < root->data)
        root->left = deleteElement(root->left, x);

    else if (x > root->data)
        root->right = deleteElement(root->right, x);

    else if (root->left != NULL && root->right != NULL) {
        TreePosition minInRight = findMin(root->right);

        root->data = minInRight->data;

        root->right = deleteElement(root->right, root->data);
    }
    else {
        TreePosition temp = root;

        if (root->left == NULL)
            root = root->right;

        else
            root = root->left;

        free(temp);
    }

    return root;
}


int deleteTree(TreePosition root)
{
    if (root == NULL)
        return EXIT_SUCCESS;

    deleteTree(root->left);
    deleteTree(root->right);

    free(root);

    return EXIT_SUCCESS;
}
