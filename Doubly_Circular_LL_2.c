/*
    Generic Doubly Circular Linked List in C

    (last) <=> | data | <=> | data | <=> (first)

    Every node owns a copy of the caller's data (void * + size),
    so the same functions work for int, double, struct or any other type.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    struct node *prev;
    void *Data;
    struct node *next;
}NODE , *PNODE , **PPNODE;

typedef void (*PRINTFN)(const void *);      // Tells Display() how to print one element

PNODE CreateNode(const void *pData , size_t iBytes)
{
    PNODE newn = NULL;

    newn = (PNODE)malloc(sizeof(NODE));
    if (newn == NULL)
    {
        return NULL;
    }

    newn->Data = malloc(iBytes);
    if (newn->Data == NULL)
    {
        free(newn);
        return NULL;
    }

    memcpy(newn->Data , pData , iBytes);
    newn->prev = NULL;
    newn->next = NULL;

    return newn;
}

void FreeNode(PNODE target)
{
    free(target->Data);
    free(target);
}

void InsertFirst(PPNODE first , PPNODE last , const void *pData , size_t iBytes)
{
    PNODE newn = CreateNode(pData , iBytes);

    if (newn == NULL)
    {
        return;
    }

    if ((*first == NULL) && (*last == NULL))        // LL is empty
    {
        *first = newn;
        *last = newn;
    }
    else
    {
        newn->next = *first;
        (*first)->prev = newn;
        *first = newn;
    }

    (*last)->next = *first;
    (*first)->prev = *last;
}

void InsertLast(PPNODE first , PPNODE last , const void *pData , size_t iBytes)
{
    PNODE newn = CreateNode(pData , iBytes);

    if (newn == NULL)
    {
        return;
    }

    if ((*first == NULL) && (*last == NULL))        // LL is empty
    {
        *first = newn;
        *last = newn;
    }
    else
    {
        (*last)->next = newn;
        newn->prev = *last;
        *last = newn;
    }

    (*last)->next = *first;
    (*first)->prev = *last;
}

void DeleteFirst(PPNODE first , PPNODE last)
{
    PNODE temp = NULL;

    if ((*first == NULL) && (*last == NULL))        // LL is empty
    {
        return;
    }
    else if (*first == *last)                       // LL has one node
    {
        FreeNode(*first);
        *first = NULL;
        *last = NULL;
    }
    else                                            // LL has more than one node
    {
        temp = *first;
        *first = (*first)->next;
        (*last)->next = *first;
        (*first)->prev = *last;
        FreeNode(temp);
    }
}

void DeleteLast(PPNODE first , PPNODE last)
{
    PNODE temp = NULL;

    if ((*first == NULL) && (*last == NULL))        // LL is empty
    {
        return;
    }
    else if (*first == *last)                       // LL has one node
    {
        FreeNode(*first);
        *first = NULL;
        *last = NULL;
    }
    else                                            // LL has more than one node
    {
        temp = *last;
        *last = (*last)->prev;                      // No traversal needed
        (*last)->next = *first;
        (*first)->prev = *last;
        FreeNode(temp);
    }
}

int Count(PNODE first , PNODE last)
{
    int iCount = 0;
    PNODE temp = first;

    if ((first == NULL) && (last == NULL))
    {
        return 0;
    }

    do
    {
        iCount++;
        temp = temp->next;
    } while (temp != first);

    return iCount;
}

void Display(PNODE first , PNODE last , PRINTFN Print)
{
    PNODE temp = first;

    if ((first == NULL) && (last == NULL))
    {
        printf("Linked List is empty\n");
        return;
    }

    printf("(last) <=> ");
    do
    {
        printf("| ");
        Print(temp->Data);
        printf(" | <=> ");
        temp = temp->next;
    } while (temp != first);

    printf("(first)\n");
}

void InsertAtPos(PPNODE first , PPNODE last , const void *pData , size_t iBytes , int iPos)
{
    int i = 0;
    int iSize = Count(*first , *last);
    PNODE temp = NULL;
    PNODE newn = NULL;

    if ((iPos < 1) || (iPos > iSize + 1))
    {
        printf("Invalid Position\n");
        return;
    }

    if (iPos == 1)
    {
        InsertFirst(first , last , pData , iBytes);
    }
    else if (iPos == iSize + 1)
    {
        InsertLast(first , last , pData , iBytes);
    }
    else
    {
        newn = CreateNode(pData , iBytes);
        if (newn == NULL)
        {
            return;
        }

        temp = *first;
        for (i = 1 ; i < iPos - 1 ; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next->prev = newn;

        newn->prev = temp;
        temp->next = newn;
    }
}

void DeleteAtPos(PPNODE first , PPNODE last , int iPos)
{
    int i = 0;
    int iSize = Count(*first , *last);
    PNODE temp = NULL;
    PNODE target = NULL;

    if ((iPos < 1) || (iPos > iSize))
    {
        printf("Invalid Position\n");
        return;
    }

    if (iPos == 1)
    {
        DeleteFirst(first , last);
    }
    else if (iPos == iSize)
    {
        DeleteLast(first , last);
    }
    else
    {
        temp = *first;
        for (i = 1 ; i < iPos - 1 ; i++)
        {
            temp = temp->next;
        }

        target = temp->next;
        temp->next = target->next;
        target->next->prev = temp;
        FreeNode(target);
    }
}

void DeleteAll(PPNODE first , PPNODE last)
{
    while (*first != NULL)
    {
        DeleteFirst(first , last);
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
//  Demo
/////////////////////////////////////////////////////////////////////////////////////////

typedef struct student
{
    int RollNo;
    char Name[20];
}STUDENT;

void PrintInt(const void *pData)
{
    printf("%d" , *(const int *)pData);
}

void PrintStudent(const void *pData)
{
    const STUDENT *s = (const STUDENT *)pData;
    printf("%d %s" , s->RollNo , s->Name);
}

int main(void)
{
    PNODE head = NULL;
    PNODE tail = NULL;
    PNODE shead = NULL;
    PNODE stail = NULL;
    int Arr[] = {51 , 21 , 11 , 101 , 111 , 121};
    int iValue = 100;
    int i = 0;
    STUDENT s1 = {1 , "Amit"};
    STUDENT s2 = {2 , "Neha"};
    STUDENT s3 = {3 , "Rahul"};

    printf("----- Linked List of int -----\n");

    for (i = 0 ; i < 3 ; i++)
    {
        InsertFirst(&head , &tail , &Arr[i] , sizeof(int));
    }
    for (i = 3 ; i < 6 ; i++)
    {
        InsertLast(&head , &tail , &Arr[i] , sizeof(int));
    }
    Display(head , tail , PrintInt);
    printf("Number of Nodes are : %d\n\n" , Count(head , tail));

    DeleteFirst(&head , &tail);
    DeleteLast(&head , &tail);
    printf("After DeleteFirst and DeleteLast\n");
    Display(head , tail , PrintInt);
    printf("Number of Nodes are : %d\n\n" , Count(head , tail));

    InsertAtPos(&head , &tail , &iValue , sizeof(iValue) , 3);
    printf("After InsertAtPos 3\n");
    Display(head , tail , PrintInt);
    printf("Number of Nodes are : %d\n\n" , Count(head , tail));

    DeleteAtPos(&head , &tail , 3);
    printf("After DeleteAtPos 3\n");
    Display(head , tail , PrintInt);
    printf("Number of Nodes are : %d\n\n" , Count(head , tail));

    printf("----- Linked List of struct student -----\n");

    InsertLast(&shead , &stail , &s1 , sizeof(s1));
    InsertLast(&shead , &stail , &s3 , sizeof(s3));
    InsertAtPos(&shead , &stail , &s2 , sizeof(s2) , 2);
    Display(shead , stail , PrintStudent);
    printf("Number of Nodes are : %d\n" , Count(shead , stail));

    DeleteAll(&head , &tail);
    DeleteAll(&shead , &stail);

    return EXIT_SUCCESS;
}
