/*
    Generic Doubly Circular Linked List in Java

    (last) <=> | data | <=> | data | <=> (first)
*/

class DoublyCLNode<T>
{
    public T Data;
    public DoublyCLNode<T> prev;
    public DoublyCLNode<T> next;

    public DoublyCLNode(T Value)
    {
        this.Data = Value;
        this.prev = null;
        this.next = null;
    }
}

class DoublyCL<T>
{
    private DoublyCLNode<T> first;
    private DoublyCLNode<T> last;
    private int iCount;

    public DoublyCL()
    {
        this.first = null;
        this.last = null;
        this.iCount = 0;
    }

    public void InsertFirst(T Value)
    {
        DoublyCLNode<T> newn = new DoublyCLNode<T>(Value);

        if (first == null)                  // LL is empty
        {
            first = newn;
            last = newn;
        }
        else
        {
            newn.next = first;
            first.prev = newn;
            first = newn;
        }

        last.next = first;
        first.prev = last;

        iCount++;
    }

    public void InsertLast(T Value)
    {
        DoublyCLNode<T> newn = new DoublyCLNode<T>(Value);

        if (first == null)                  // LL is empty
        {
            first = newn;
            last = newn;
        }
        else
        {
            last.next = newn;
            newn.prev = last;
            last = newn;
        }

        last.next = first;
        first.prev = last;

        iCount++;
    }

    public void InsertAtPos(T Value , int iPos)
    {
        if ((iPos < 1) || (iPos > iCount + 1))
        {
            System.out.println("Invalid Position");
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
            DoublyCLNode<T> newn = new DoublyCLNode<T>(Value);
            DoublyCLNode<T> temp = first;
            for (int i = 1 ; i < iPos - 1 ; i++)
            {
                temp = temp.next;
            }

            newn.next = temp.next;
            temp.next.prev = newn;

            newn.prev = temp;
            temp.next = newn;

            iCount++;
        }
    }

    public void DeleteFirst()
    {
        if (first == null)                  // LL is empty
        {
            return;
        }
        else if (first == last)             // LL has one node
        {
            first = null;
            last = null;
        }
        else                                // LL has more than one node
        {
            first = first.next;
            last.next = first;
            first.prev = last;
        }

        iCount--;
    }

    public void DeleteLast()
    {
        if (first == null)                  // LL is empty
        {
            return;
        }
        else if (first == last)             // LL has one node
        {
            first = null;
            last = null;
        }
        else                                // LL has more than one node
        {
            last = last.prev;              // No traversal needed
            last.next = first;
            first.prev = last;
        }

        iCount--;
    }

    public void DeleteAtPos(int iPos)
    {
        if ((iPos < 1) || (iPos > iCount))
        {
            System.out.println("Invalid Position");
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
            DoublyCLNode<T> temp = first;
            for (int i = 1 ; i < iPos - 1 ; i++)
            {
                temp = temp.next;
            }

            DoublyCLNode<T> target = temp.next;
            temp.next = target.next;
            target.next.prev = temp;

            iCount--;
        }
    }

    public void Display()
    {
        DoublyCLNode<T> temp = first;

        if (first == null)
        {
            System.out.println("Linked List is empty");
            return;
        }

        System.out.print("(last) <=> ");
        do
        {
            System.out.print("| " + temp.Data + " | <=> ");
            temp = temp.next;
        } while (temp != first);
        System.out.println("(first)");
    }

    public int Count()
    {
        return iCount;
    }
}

class Doubly_Circular_LL
{
    public static void main(String A[])
    {
        System.out.println("----- Linked List of Integer -----");
        DoublyCL<Integer> obj = new DoublyCL<>();

        obj.InsertFirst(51);
        obj.InsertFirst(21);
        obj.InsertFirst(11);
        obj.InsertLast(101);
        obj.InsertLast(111);
        obj.InsertLast(121);
        obj.Display();
        System.out.println("Number of Nodes are : " + obj.Count() + "\n");

        obj.DeleteFirst();
        obj.DeleteLast();
        System.out.println("After DeleteFirst and DeleteLast");
        obj.Display();
        System.out.println("Number of Nodes are : " + obj.Count() + "\n");

        obj.InsertAtPos(100 , 3);
        System.out.println("After InsertAtPos 3");
        obj.Display();
        System.out.println("Number of Nodes are : " + obj.Count() + "\n");

        obj.DeleteAtPos(3);
        System.out.println("After DeleteAtPos 3");
        obj.Display();
        System.out.println("Number of Nodes are : " + obj.Count() + "\n");

        System.out.println("----- Linked List of String -----");
        DoublyCL<String> sobj = new DoublyCL<>();

        sobj.InsertLast("Amit");
        sobj.InsertLast("Rahul");
        sobj.InsertAtPos("Neha" , 2);
        sobj.Display();
        System.out.println("Number of Nodes are : " + sobj.Count());
    }
}
