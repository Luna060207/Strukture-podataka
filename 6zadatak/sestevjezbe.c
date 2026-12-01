#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define EXIT_SUCCESS 0
#define FILE_OPEN_ERROR -1
#define MALLOC_ERROR -2
#define SCANF_ERROR -3

struct article;
typedef struct article* ArticlePosition;
typedef struct article {
    char name[50];
    int quantity;
    int price;
    ArticlePosition next;
} Article;

struct receipt;
typedef struct receipt* ReceiptPosition;
typedef struct receipt {
    char date[11];
    Article headArticle;
    ReceiptPosition next;
} Receipt;

int insertArticle(ArticlePosition head, ArticlePosition newArticle);
int insertReceipt(ReceiptPosition head, ReceiptPosition newReceipt);
int readReceipt(char* fileName, ReceiptPosition headReceipt);
int printArticles(ArticlePosition current);
int printReceipts(ReceiptPosition current);
int findArticleInPeriod(ReceiptPosition currentReceipt, char* articleName,
    char* startDate, char* endDate, int* totalMoney, int* totalQuantity);
int deleteArticles(ArticlePosition head);
int deleteReceipts(ReceiptPosition head);

int main()
{
    int totalMoney = 0, totalQuantity = 0;
    char articleName[50] = { 0 };
    char startDate[11] = { 0 }, endDate[11] = { 0 };
    char fileName[MAX_LINE] = { 0 };
    FILE* filePointer = NULL;

    Receipt headReceipt = { .date = {0}, .headArticle = {.name = {0}, .quantity = 0, .price = 0, .next = NULL }, .next = NULL };

    filePointer = fopen("racuni.txt", "r");
    if (filePointer == NULL) {
        printf("Ne mogu otvoriti racuni.txt.\n");
        return FILE_OPEN_ERROR;
    }

    while (fgets(fileName, MAX_LINE, filePointer) != NULL) {
        fileName[strcspn(fileName, "\r\n")] = '\0';
        if (fileName[0] != '\0') {
            if (readReceipt(fileName, &headReceipt) != EXIT_SUCCESS) {
                fclose(filePointer);
                deleteReceipts(&headReceipt);
                return FILE_OPEN_ERROR;
            }
        }
    }
    fclose(filePointer);

    printf("\nPopis racuna:\n");
    printReceipts(headReceipt.next);

    printf("\nUnesite naziv artikla: ");
    if (scanf("%49s", articleName) != 1) {
        deleteReceipts(&headReceipt);
        return SCANF_ERROR;
    }

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    if (scanf("%10s", startDate) != 1) {
        deleteReceipts(&headReceipt);
        return SCANF_ERROR;
    }

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    if (scanf("%10s", endDate) != 1) {
        deleteReceipts(&headReceipt);
        return SCANF_ERROR;
    }

    findArticleInPeriod(headReceipt.next, articleName, startDate, endDate,
        &totalMoney, &totalQuantity);

    printf("\nArtikl: %s\n", articleName);
    printf("Ukupno kupljeno: %d\n", totalQuantity);
    printf("Ukupno potroseno: %d\n", totalMoney);

    deleteReceipts(&headReceipt);
    return EXIT_SUCCESS;
}


int insertArticle(ArticlePosition head, ArticlePosition newArticle)
{
    ArticlePosition current = head;

    while (current->next != NULL && strcmp(current->next->name, newArticle->name) < 0)
        current = current->next;

    newArticle->next = current->next;
    current->next = newArticle;
    return EXIT_SUCCESS;
}


int insertReceipt(ReceiptPosition head, ReceiptPosition newReceipt)
{
    ReceiptPosition current = head;

    while (current->next != NULL && strcmp(current->next->date, newReceipt->date) <= 0)
        current = current->next;

    newReceipt->next = current->next;
    current->next = newReceipt;
    return EXIT_SUCCESS;
}


int readReceipt(char* fileName, ReceiptPosition headReceipt)
{
    char line[MAX_LINE] = { 0 };
    FILE* filePointer = NULL;
    ReceiptPosition newReceipt = NULL;
    ArticlePosition newArticle = NULL;
    int quantity, price;
    char name[50];

    filePointer = fopen(fileName, "r");
    if (filePointer == NULL) {
        printf("Ne mogu otvoriti datoteku %s.\n", fileName);
        return FILE_OPEN_ERROR;
    }

    newReceipt = (ReceiptPosition)malloc(sizeof(Receipt));
    if (newReceipt == NULL) {
        fclose(filePointer);
        return MALLOC_ERROR;
    }
    newReceipt->headArticle.next = NULL;
    newReceipt->next = NULL;

    if (fgets(newReceipt->date, sizeof(newReceipt->date), filePointer) == NULL) {
        free(newReceipt);
        fclose(filePointer);
        return SCANF_ERROR;
    }
    newReceipt->date[strcspn(newReceipt->date, "\r\n")] = '\0';

    while (fgets(line, sizeof(line), filePointer) != NULL) {
        if (sscanf(line, " %49[^,], %d, %d", name, &quantity, &price) != 3)
            continue;

        newArticle = (ArticlePosition)malloc(sizeof(Article));
        if (newArticle == NULL) {
            deleteArticles(&newReceipt->headArticle);
            free(newReceipt);
            fclose(filePointer);
            return MALLOC_ERROR;
        }

        strcpy(newArticle->name, name);
        newArticle->quantity = quantity;
        newArticle->price = price;
        newArticle->next = NULL;
        insertArticle(&newReceipt->headArticle, newArticle);
    }

    fclose(filePointer);
    insertReceipt(headReceipt, newReceipt);
    return EXIT_SUCCESS;
}


int printArticles(ArticlePosition current)
{
    while (current != NULL) {
        printf("    %s, %d kom, %d\n", current->name, current->quantity, current->price);
        current = current->next;
    }
    return EXIT_SUCCESS;
}


int printReceipts(ReceiptPosition current)
{
    while (current != NULL) {
        printf("Racun - datum: %s\n", current->date);
        printArticles(current->headArticle.next);
        current = current->next;
    }
    return EXIT_SUCCESS;
}


int findArticleInPeriod(ReceiptPosition currentReceipt, char* articleName,
    char* startDate, char* endDate, int* totalMoney, int* totalQuantity)
{
    ArticlePosition currentArticle;

    while (currentReceipt != NULL && strcmp(currentReceipt->date, startDate) < 0)
        currentReceipt = currentReceipt->next;

    while (currentReceipt != NULL && strcmp(currentReceipt->date, endDate) <= 0) {
        currentArticle = currentReceipt->headArticle.next;

        while (currentArticle != NULL) {
            if (strcmp(currentArticle->name, articleName) == 0) {
                *totalMoney += currentArticle->quantity * currentArticle->price;
                *totalQuantity += currentArticle->quantity;
            }
            currentArticle = currentArticle->next;
        }
        currentReceipt = currentReceipt->next;
    }
    return EXIT_SUCCESS;
}


int deleteArticles(ArticlePosition head)
{
    ArticlePosition temp;

    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }
    return EXIT_SUCCESS;
}


int deleteReceipts(ReceiptPosition head)
{
    ReceiptPosition temp;

    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        deleteArticles(&temp->headArticle);
        free(temp);
    }
    return EXIT_SUCCESS;
}
