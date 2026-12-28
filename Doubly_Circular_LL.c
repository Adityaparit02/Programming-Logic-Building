#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    struct node *prev;
    int Data;
    struct node *next;
}NODE,*PNODE,**PPNODE;

void InsertFirst(PPNODE first , PPNODE last , int iNo)
{
    PNODE newn = NULL;
    newn = (PNODE)malloc(sizeof(NODE));

    newn->Data = iNo;
    newn->next = NULL;
    newn->prev = NULL;

    if ((*first == NULL) && (*last == NULL))
    {
        *first = newn;
        *last = newn;
        newn->next = newn;
        newn->prev = newn;

        (*last)->next = *first;
        (*first)->prev = *last;
    }

    else
    {
        newn->next = *first;
        (*first)->prev = newn;

        *first = newn;

        (*last)->next = newn;
        (*first)->prev = *last;
    }
}

void InsertLast(PPNODE first , PPNODE last , int iNo)
{
    PNODE newn = NULL;
    newn = (PNODE)malloc(sizeof(NODE));

    newn->Data = iNo;
    newn->next = NULL;
    newn->prev = NULL;

    if ((*first == NULL) && (*last == NULL))
    {
        *first = newn;
        *last = newn;
        newn->next = newn;
        newn->prev = newn;

        (*last)->next = *first;
        (*first)->prev = *last;
    }

    else
    {
        (*last)->next = newn;
        newn->prev = *last;

        *last = newn;

        (*last)->next = *first;
        (*first)->prev = *last;

    }

}

void Display(PNODE first , PNODE last)
{
    if ((first == NULL) && (last == NULL))
    {
        return;
    }

    
    do
    {
        printf("| %d | <=> ", first->Data);
        first = first->next;
    } while (first != last->next);
        
        printf("\n");

}

int Count(PNODE first , PNODE last)
{
    int iCount = 0;

    if ((first == NULL) && (last == NULL))
    {
        return 0;
    }

    do
    {
        iCount++;
        first = first->next;
    } while (first != last->next);

    return iCount;
}

void DeleteFirst(PPNODE first , PPNODE last)
{
    if ((*first == NULL) && (*last == NULL))
    {
        return;
    }

    else if (*first == *last)
    {
        free(*first);

        *first = NULL;
        *last = NULL;
    }

    else
    {
        *first = (*first)->next;
        free((*first)->prev);

        (*last)->next = *first;
        (*first)->prev = *last;
    }
    

}

void DeleteLast(PPNODE first , PPNODE last)
{
    if ((*first == NULL) && (*last == NULL))
    {
        return;
    }

    else if (*first == *last)
    {
        free(*first);

        *first = NULL;
        *last = NULL;
    }

    else
    {
        *last = (*last)->prev;

        free((*last)->next);

        (*last)->next = *first;
        (*first)->prev = *last;
    }
}


void InsertAtPos(PPNODE first , PPNODE last , int iNo , int iPos)
{

    int i = 0;
    int iSize = 0;

    PNODE temp = NULL;
    temp = *first;
    iSize = Count(*first , *last);
    
    if ((iPos > iSize +1 ) || (iPos < 1))
    {
        return;
    }

    if (iPos == 1)
    {
        InsertFirst(first , last , iNo);
    }

    else if (iPos == iSize +1)
    {   
        InsertLast(first,last,iNo);
    }

    else
    {   
        PNODE newn= NULL;

        newn = (PNODE)malloc(sizeof(NODE));

        newn->Data = iNo;
        newn->next = NULL;
        newn->prev = NULL;

        temp = *first;

        for (i = 1 ; i < iPos-1 ; i++)
        {
            temp = temp ->next;
        }

        newn->next = temp->next;
        temp->next->prev = newn;

        temp->next = newn;
        newn->prev = temp;
    }

}   


void DeleteAtPos(PPNODE first , PPNODE last , int iPos)
{
    int i = 0;
    int iSize= 0;
    PNODE temp = NULL;
    PNODE target = NULL;

    iSize = Count(*first , *last);
    
    if ((iPos > iSize  ) || (iPos < 1))
    {
        return;
    }

    if (iPos == 1)
    {
        DeleteFirst(first , last);
    }

    else if (iPos == iSize )
    {   
        DeleteLast(first,last);
    }

    else
    {
        temp = *first;

        for (i = 1 ; i < iPos-1 ; i++)
        {
            temp = temp->next;
        }
        target = temp->next;

        temp ->next = temp->next->next;
        temp->next->prev = temp;

        free(target);
    }

}   

int main()
{
    PNODE head = NULL;
    PNODE tail = NULL;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InsertFirst(&head , &tail , 51);
    InsertFirst(&head , &tail , 21);
    InsertFirst(&head , &tail , 11);

    Display(head , tail);
    printf("Number of Nodes in Linked List : %d\n",Count(head,tail));
    printf("\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InsertLast(&head , &tail , 101);
    InsertLast(&head , &tail , 111);
    InsertLast(&head , &tail , 121);

    Display(head , tail);
    printf("Number of Nodes in Linked List : %d\n",Count(head,tail));
    printf("\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    DeleteFirst(&head , &tail);
    
    Display(head , tail);
    printf("Number of Nodes in Linked List : %d\n",Count(head,tail));
    printf("\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    DeleteLast(&head , &tail);
    
    Display(head , tail);
    printf("Number of Nodes in Linked List : %d\n",Count(head,tail));
    printf("\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InsertAtPos(&head , &tail , 100 , 3);
    
    Display(head , tail);
    printf("Number of Nodes in Linked List : %d\n",Count(head,tail));
    printf("\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    DeleteAtPos(&head , &tail , 3);
        
    Display(head , tail);
    printf("Number of Nodes in Linked List : %d\n",Count(head,tail));
    printf("\n");

    return EXIT_SUCCESS;
}
