class node
{
    public node prev;
    public int Data;
    public node next;

    node(int iNo)
    {
        this.prev = null;
        this.Data = iNo;
        this.next = null;
    }
}

class DoublyCL
{
    public node first;
    public node last;
    public int iCount;

    DoublyCL()
    {
        this.first = null;
        this.last = null;
        this.iCount = 0;
    }

    public void InsertFirst(int iNo)
    {
        node newn = new node(iNo);

        if (first == null)
        {
            first = newn;
            last = newn;

            last.next = first;
            first.prev = last;
        }   

        else
        {
            newn.next = first;
            first = newn;

            newn.prev = last;

            last.next = first;
            first.prev = last;
        }
        iCount++;
    }

    public void InsertLast(int iNo)
    {
        node newn = new node(iNo);

        if (first == null)
        {
            first = newn;
            last = newn;

            last.next = first;
            first.prev = last;
        }

        else
        {
            last.next = newn;

            newn.prev = last;
            last = newn;

            last.next = first;
            first.prev = last;

        }
        iCount++;

    }

    public void InsertAtPos(int iNo , int iPos)
    {
        int i = 0 ;
        node temp = null;
        int iSize = Count();

        if ( (iPos<1)|| (iPos > iSize+1))
        {
            return;
        }

        if ( iPos ==1)
        {
            InsertFirst(iNo);
        }

        else if (iPos == iSize+1)
        {   
            InsertLast(iNo);
        }

        else
        {
            node newn = new node(iNo);
            temp = first;
            for ( i = 1; i< iPos-1;i++)
            {
                temp = temp.next;
            }

            newn.next = temp.next;

            newn.prev = temp;
            temp.next.prev = newn;

            temp.next = newn;
            iCount++;
        }
    }

    public void DeleteFirst()
    {
        
        if (first == null)
        {
            return;
        }

        else if( first == last)
        {
            first = null;
            last = null;
        }

        else
        {
            first = first.next;

            last.next = first;
            first.prev = last;
        }
        iCount--;
    }

    public void DeleteLast()
    {
        if (first == null)
        {
            return;
        }

        else if( first == last)
        {
            first = null;
            last = null;
        }

        else
        {
            last = last.prev;

            first.prev = last;
            last.next = first;

        }
        iCount--;        

    }
    public void DeleteAtPos(int iPos)
    {

        int i = 0;
        node temp = null;
        int iSize = Count();


        if ((iPos < 1) || (iPos > iSize))
        {
            return ;
        }

        if ( iPos == 1)
        {
            DeleteFirst();
        }

        else if ( iPos == iSize)
        {
            DeleteLast();
        }

        else
        {
            temp = first;
            for ( i = 1 ; i < iPos -1 ; i++)
            {
                temp = temp.next;
            }

            temp.next = temp.next.next;
            temp.next.prev = temp;
            iCount--;
        }
    }
    public void Display()
    {
        node temp = null;

        if ( (first == null) && (last == null))
        {
            return;
        }

        temp = first;
        do
        {
            System.out.print("| "+temp.Data+" |"+"<=>" );
            temp = temp.next;
        }while(temp != last.next);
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
        DoublyCL obj = new DoublyCL();

        obj.InsertFirst(51);
        obj.InsertFirst(21);
        obj.InsertFirst(11);

        obj.Display();
        System.out.println("Number of Nodes in Linked List Are : "+obj.Count()+"\n\n");

        obj.InsertLast(101);
        obj.InsertLast(111);
        obj.InsertLast(121);
        
        obj.Display();
        System.out.println("Number of Nodes in Linked List Are : "+obj.Count()+"\n\n");


        obj.DeleteFirst();

        obj.Display();
        System.out.println("Number of Nodes in Linked List Are : "+obj.Count()+"\n\n");


        obj.DeleteLast();

        obj.Display();
        System.out.println("Number of Nodes in Linked List Are : "+obj.Count()+"\n\n");


        obj.InsertAtPos(100, 3);

        obj.Display();
        System.out.println("Number of Nodes in Linked List Are : "+obj.Count()+"\n\n");
        
        
        obj.DeleteAtPos(3);

        obj.Display();
        System.out.println("Number of Nodes in Linked List Are : "+obj.Count()+"\n\n");

    }
}