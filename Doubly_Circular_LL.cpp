#include <iostream>
using namespace std;

#pragma pack(1)
typedef struct node
{
    struct node *prev;
    int Data;
    struct node *next;
}NODE,*PNODE,**PPNODE;

#pragma pack(1)
class DoublyCL{

    public:
        PNODE head ;
        PNODE tail ;
        int iCount ;

        DoublyCL()
        {
            head = NULL;
            tail = NULL;
            iCount = 0;
        }
        void InsertFirst(int iNo)
        {
            PNODE newn = NULL;
            PNODE temp = NULL;

            temp = head ;

            newn = new NODE;

            newn->Data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if ((head == NULL) && (tail == NULL))
            {
                head = newn;
                tail = newn;
                newn->next = newn;
                newn->prev = newn;

                (tail)->next = head;
                (head)->prev = tail;
            }

            else
            {
                newn->next = head;
                (head)->prev = newn;

                head = newn;

                (tail)->next = newn;
                (head)->prev = tail;
            }
            iCount++;
        }

        void InsertLast(int iNo)
        {
            PNODE newn = NULL;
            newn = new NODE;

            newn->Data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if ((head == NULL) && (tail == NULL))
            {
                head = newn;
                tail = newn;
                newn->next = newn;
                newn->prev = newn;

                (tail)->next = head;
                (head)->prev = tail;
            }

            else
            {
                (tail)->next = newn;
                newn->prev = tail;

                tail = newn;

                (tail)->next = head;
                (head)->prev = tail;

            }
            iCount++;
        }

        void Display()
        {
            PNODE temp = NULL;
            temp = head;

            if ((head == NULL) && (tail == NULL))
            {
                return;
            }

            
            do
            {
                printf("| %d | <=> ", temp->Data);
                temp = temp->next;
            } while ( temp!= tail->next);
                
                printf("\n");

        }

        int Count()
        {
            return iCount;
        }

        void DeleteFirst()
        {
            if ((head == NULL) && (tail == NULL))
            {
                return;
            }

            else if (head == tail)
            {
                free(head);

                head = NULL;
                tail = NULL;
            }

            else
            {
                head = (head)->next;
                free((head)->prev);

                (tail)->next = head;
                (head)->prev = tail;
            }
            
            iCount--;
        }

        void DeleteLast()
        {
            if ((head == NULL) && (tail == NULL))
            {
                return;
            }

            else if (head == tail)
            {
                free(head);

                head = NULL;
                tail = NULL;
            }

            else
            {
                tail = (tail)->prev;

                free((tail)->next);

                (tail)->next = head;
                (head)->prev = tail;
            }
            iCount--;
        }


        void InsertAtPos(int iNo , int iPos)
        {

            int i = 0;
            int iSize = 0;

            PNODE temp = NULL;
            temp = head;
            iSize = Count();
            
            if ((iPos > iSize +1 ) || (iPos < 1))
            {
                return;
            }

            if (iPos == 1)
            {
                InsertFirst(iNo);
            }

            else if (iPos == iSize +1)
            {   
                InsertLast(iNo);
            }

            else
            {   
                PNODE newn= NULL;

                newn = new NODE;

                newn->Data = iNo;
                newn->next = NULL;
                newn->prev = NULL;

                temp = head;

                for (i = 1 ; i < iPos-1 ; i++)
                {
                    temp = temp ->next;
                }

                newn->next = temp->next;
                temp->next->prev = newn;

                temp->next = newn;
                newn->prev = temp;

                iCount++;
            }

        }   


        void DeleteAtPos(int iPos)
        {
            int i = 0;
            int iSize= 0;
            PNODE temp = NULL;
            PNODE target = NULL;

            iSize = Count();
            
            if ((iPos > iSize  ) || (iPos < 1))
            {
                return;
            }

            if (iPos == 1)
            {
                DeleteFirst();
            }

            else if (iPos == iSize )
            {   
                DeleteLast();
            }

            else
            {
                temp = head;

                for (i = 1 ; i < iPos-1 ; i++)
                {
                    temp = temp->next;
                }
                target = temp->next;

                temp ->next = temp->next->next;
                temp->next->prev = temp;

                free(target);
                iCount--;
            }
        }   
};
int main()
{
    DoublyCL obj;

    obj.InsertFirst(51);
    obj.InsertFirst(21);
    obj.InsertFirst(11);
    obj.Display();
    cout<<"Number of Nodes in Linked List Are :"<<obj.Count()<<"\n";


    obj.InsertLast(101);
    obj.InsertLast(111);
    obj.InsertLast(121);
    obj.Display();
    cout<<"Number of Nodes in Linked List Are :"<<obj.Count()<<"\n";

    obj.DeleteFirst();
    obj.Display();
    cout<<"Number of Nodes in Linked List Are :"<<obj.Count()<<"\n";


    obj.DeleteLast();
    obj.Display();
    cout<<"Number of Nodes in Linked List Are :"<<obj.Count()<<"\n";

    obj.InsertAtPos(100,3);
    obj.Display();
    cout<<"Number of Nodes in Linked List Are :"<<obj.Count()<<"\n";


    obj.DeleteAtPos(3);
    obj.Display();
    cout<<"Number of Nodes in Linked List Are :"<<obj.Count()<<"\n";



    return EXIT_SUCCESS;
}
