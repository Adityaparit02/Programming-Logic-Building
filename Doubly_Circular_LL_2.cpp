/*
    Generic Doubly Circular Linked List in C++

    (last) <=> | data | <=> | data | <=> (first)
*/

#include <iostream>
#include <string>
using namespace std;

template <class T>
class DoublyCLNode
{
    public:
        T Data;
        DoublyCLNode<T> *prev;
        DoublyCLNode<T> *next;

        DoublyCLNode(const T &Value) : Data(Value)
        {
            prev = NULL;
            next = NULL;
        }
};

template <class T>
class DoublyCL
{
    private:
        DoublyCLNode<T> *first;
        DoublyCLNode<T> *last;
        int iCount;

        // Copying would make two objects free the same nodes, so it is not allowed
        DoublyCL(const DoublyCL &);
        DoublyCL & operator=(const DoublyCL &);

    public:
        DoublyCL()
        {
            first = NULL;
            last = NULL;
            iCount = 0;
        }

        ~DoublyCL()
        {
            while (first != NULL)
            {
                DeleteFirst();
            }
        }

        void InsertFirst(const T &Value)
        {
            DoublyCLNode<T> *newn = new DoublyCLNode<T>(Value);

            if (first == NULL)                  // LL is empty
            {
                first = newn;
                last = newn;
            }
            else
            {
                newn->next = first;
                first->prev = newn;
                first = newn;
            }

            last->next = first;
            first->prev = last;

            iCount++;
        }

        void InsertLast(const T &Value)
        {
            DoublyCLNode<T> *newn = new DoublyCLNode<T>(Value);

            if (first == NULL)                  // LL is empty
            {
                first = newn;
                last = newn;
            }
            else
            {
                last->next = newn;
                newn->prev = last;
                last = newn;
            }

            last->next = first;
            first->prev = last;

            iCount++;
        }

        void InsertAtPos(const T &Value , int iPos)
        {
            if ((iPos < 1) || (iPos > iCount + 1))
            {
                cout << "Invalid Position" << endl;
                return;
            }

            if (iPos == 1)
            {
                InsertFirst(Value);
            }
            else if (iPos == iCount + 1)
            {
                InsertLast(Value);
            }
            else
            {
                DoublyCLNode<T> *newn = new DoublyCLNode<T>(Value);
                DoublyCLNode<T> *temp = first;
                for (int i = 1 ; i < iPos - 1 ; i++)
                {
                    temp = temp->next;
                }

                newn->next = temp->next;
                temp->next->prev = newn;

                newn->prev = temp;
                temp->next = newn;

                iCount++;
            }
        }

        void DeleteFirst()
        {
            if (first == NULL)                  // LL is empty
            {
                return;
            }
            else if (first == last)             // LL has one node
            {
                delete first;
                first = NULL;
                last = NULL;
            }
            else                                // LL has more than one node
            {
                DoublyCLNode<T> *temp = first;
                first = first->next;
                last->next = first;
                first->prev = last;
                delete temp;
            }

            iCount--;
        }

        void DeleteLast()
        {
            if (first == NULL)                  // LL is empty
            {
                return;
            }
            else if (first == last)             // LL has one node
            {
                delete first;
                first = NULL;
                last = NULL;
            }
            else                                // LL has more than one node
            {
                DoublyCLNode<T> *temp = last;
                last = last->prev;              // No traversal needed
                last->next = first;
                first->prev = last;
                delete temp;
            }

            iCount--;
        }

        void DeleteAtPos(int iPos)
        {
            if ((iPos < 1) || (iPos > iCount))
            {
                cout << "Invalid Position" << endl;
                return;
            }

            if (iPos == 1)
            {
                DeleteFirst();
            }
            else if (iPos == iCount)
            {
                DeleteLast();
            }
            else
            {
                DoublyCLNode<T> *temp = first;
                for (int i = 1 ; i < iPos - 1 ; i++)
                {
                    temp = temp->next;
                }

                DoublyCLNode<T> *target = temp->next;
                temp->next = target->next;
                target->next->prev = temp;
                delete target;

                iCount--;
            }
        }

        void Display() const
        {
            DoublyCLNode<T> *temp = first;

            if (first == NULL)
            {
                cout << "Linked List is empty" << endl;
                return;
            }

            cout << "(last) <=> ";
            do
            {
                cout << "| " << temp->Data << " | <=> ";
                temp = temp->next;
            } while (temp != first);
            cout << "(first)" << endl;
        }

        int Count() const
        {
            return iCount;
        }
};

int main()
{
    cout << "----- Linked List of int -----" << endl;
    DoublyCL<int> obj;

    obj.InsertFirst(51);
    obj.InsertFirst(21);
    obj.InsertFirst(11);
    obj.InsertLast(101);
    obj.InsertLast(111);
    obj.InsertLast(121);
    obj.Display();
    cout << "Number of Nodes are : " << obj.Count() << endl << endl;

    obj.DeleteFirst();
    obj.DeleteLast();
    cout << "After DeleteFirst and DeleteLast" << endl;
    obj.Display();
    cout << "Number of Nodes are : " << obj.Count() << endl << endl;

    obj.InsertAtPos(100 , 3);
    cout << "After InsertAtPos 3" << endl;
    obj.Display();
    cout << "Number of Nodes are : " << obj.Count() << endl << endl;

    obj.DeleteAtPos(3);
    cout << "After DeleteAtPos 3" << endl;
    obj.Display();
    cout << "Number of Nodes are : " << obj.Count() << endl << endl;

    cout << "----- Linked List of string -----" << endl;
    DoublyCL<string> sobj;

    sobj.InsertLast("Amit");
    sobj.InsertLast("Rahul");
    sobj.InsertAtPos("Neha" , 2);
    sobj.Display();
    cout << "Number of Nodes are : " << sobj.Count() << endl;

    return 0;
}
