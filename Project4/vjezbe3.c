
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

#define FILE_ERROR_OPEN -1
#define MALLOC_ERROR -2
#define SCANF_ERROR -3

typedef struct Poly* Position;

typedef struct Poly {
    int coeff;
    int power;
    Position next;
} Polynom;

int addMonoToPoly(Position, Position);
int strToPoly(Position, char*);
int printPoly(Position);
int deletePoly(Position);
int polySum(Position, Position, Position);
int polyProduct(Position, Position, Position);

int main()
{
    Polynom headF = { 0, 0, NULL };
    Polynom headS = { 0, 0, NULL };
    Polynom headSum = { 0, 0, NULL };
    Polynom headProduct = { 0, 0, NULL };

    char buffer[MAX_LINE] = { 0 };

    FILE* filePointer = NULL;
    int status = EXIT_SUCCESS;

    filePointer = fopen("polynomials.txt", "r");

    if (filePointer == NULL) {
        printf("File could not be opened.\n");
        return FILE_ERROR_OPEN;
    }

   
    if (fgets(buffer, MAX_LINE, filePointer) == NULL) {
        status = SCANF_ERROR;
        goto cleanup;
    }

    status = strToPoly(&headF, buffer);
    if (status != EXIT_SUCCESS)
        goto cleanup;

   
    if (fgets(buffer, MAX_LINE, filePointer) == NULL) {
        status = SCANF_ERROR;
        goto cleanup;
    }

    status = strToPoly(&headS, buffer);
    if (status != EXIT_SUCCESS)
        goto cleanup;

    printf("Polynomial 1: ");
    printPoly(headF.next);

    printf("Polynomial 2: ");
    printPoly(headS.next);

    
    status = polySum(&headSum, headF.next, headS.next);
    if (status != EXIT_SUCCESS)
        goto cleanup;

    printf("Sum: ");
    printPoly(headSum.next);

    
    status = polyProduct(&headProduct, headF.next, headS.next);
    if (status != EXIT_SUCCESS)
        goto cleanup;

    printf("Product: ");
    printPoly(headProduct.next);

cleanup:

    fclose(filePointer);

    deletePoly(&headF);
    deletePoly(&headS);
    deletePoly(&headSum);
    deletePoly(&headProduct);

    return status;
}

int addMonoToPoly(Position head, Position newPoly)
{
    Position q = head;
    Position temp = NULL;

    if (newPoly->coeff == 0) {
        free(newPoly);
        return EXIT_SUCCESS;
    }

    while (q->next != NULL &&
        q->next->power > newPoly->power) {
        q = q->next;
    }

   
    if (q->next != NULL &&
        q->next->power == newPoly->power) {

        q->next->coeff += newPoly->coeff;
        free(newPoly);

       
        if (q->next->coeff == 0) {
            temp = q->next;
            q->next = temp->next;
            free(temp);
        }
    }
    else {
        
        newPoly->next = q->next;
        q->next = newPoly;
    }

    return EXIT_SUCCESS;
}

int strToPoly(Position head, char* str)
{
    Position newPoly = NULL;
    int size = 0;

    while (*str != '\0') {

        while (*str == ' ' || *str == '\t' ||
            *str == '\n' || *str == '\r') {
            str++;
        }

        if (*str == '\0')
            break;

        newPoly = (Position)malloc(sizeof(Polynom));

        if (newPoly == NULL)
            return MALLOC_ERROR;

        if (sscanf(str, " %dx^%d %n",
            &newPoly->coeff,
            &newPoly->power,
            &size) != 2) {

            free(newPoly);
            return SCANF_ERROR;
        }

        newPoly->next = NULL;

        addMonoToPoly(head, newPoly);

        str += size;
    }

    return EXIT_SUCCESS;
}

int printPoly(Position first)
{
    if (first == NULL) {
        printf("0\n");
        return EXIT_SUCCESS;
    }

    if (first->coeff < 0)
        printf("-");

    printf("%d", abs(first->coeff));

    if (first->power == 1)
        printf("x");
    else if (first->power != 0)
        printf("x^%d", first->power);

    first = first->next;

    while (first != NULL) {

        if (first->coeff > 0)
            printf(" + ");
        else
            printf(" - ");

        printf("%d", abs(first->coeff));

        if (first->power == 1)
            printf("x");
        else if (first->power != 0)
            printf("x^%d", first->power);

        first = first->next;
    }

    printf("\n");

    return EXIT_SUCCESS;
}

int deletePoly(Position head)
{
    Position temp = NULL;

    while (head->next != NULL) {

        temp = head->next;
        head->next = temp->next;

        free(temp);
    }

    return EXIT_SUCCESS;
}

int polySum(Position sum, Position poly1, Position poly2)
{
    Position temp = NULL;

    while (poly1 != NULL && poly2 != NULL) {

        temp = (Position)malloc(sizeof(Polynom));

        if (temp == NULL)
            return MALLOC_ERROR;

        if (poly1->power == poly2->power) {

            temp->coeff = poly1->coeff + poly2->coeff;
            temp->power = poly1->power;

            poly1 = poly1->next;
            poly2 = poly2->next;
        }
        else if (poly1->power > poly2->power) {

            temp->coeff = poly1->coeff;
            temp->power = poly1->power;

            poly1 = poly1->next;
        }
        else {

            temp->coeff = poly2->coeff;
            temp->power = poly2->power;

            poly2 = poly2->next;
        }

        temp->next = NULL;
        addMonoToPoly(sum, temp);
    }

    
    while (poly1 != NULL) {

        temp = (Position)malloc(sizeof(Polynom));

        if (temp == NULL)
            return MALLOC_ERROR;

        temp->coeff = poly1->coeff;
        temp->power = poly1->power;
        temp->next = NULL;

        addMonoToPoly(sum, temp);

        poly1 = poly1->next;
    }

   
    while (poly2 != NULL) {

        temp = (Position)malloc(sizeof(Polynom));

        if (temp == NULL)
            return MALLOC_ERROR;

        temp->coeff = poly2->coeff;
        temp->power = poly2->power;
        temp->next = NULL;

        addMonoToPoly(sum, temp);

        poly2 = poly2->next;
    }

    return EXIT_SUCCESS;
}

int polyProduct(Position product, Position poly1, Position poly2)
{
    Position temp = NULL;
    Position poly2first = poly2;

    while (poly1 != NULL) {

        poly2 = poly2first;

        while (poly2 != NULL) {

            temp = (Position)malloc(sizeof(Polynom));

            if (temp == NULL)
                return MALLOC_ERROR;

            temp->coeff = poly1->coeff * poly2->coeff;
            temp->power = poly1->power + poly2->power;
            temp->next = NULL;

            addMonoToPoly(product, temp);

            poly2 = poly2->next;
        }

        poly1 = poly1->next;
    }

    return EXIT_SUCCESS;
}
