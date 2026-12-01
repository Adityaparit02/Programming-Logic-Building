import java.util.*;

class Digit
{
    int  CountDigits(int iNo)
    {
        int iCount = 0;

        if (iNo < 0)
        {
            iNo = -iNo;
        }

        while(iNo != 0)
        {
            iNo = iNo / 10;                       
            iCount ++;     
        }
        return  iCount;
    }
}


class program127
{

    public static void main(String A[])
    {
        int iValue = 0;
        int iRet = 0;

        Digit digit = new Digit();
        Scanner scanner = new Scanner(System.in);
        System.out.println("Enter Number : ");
        iValue = scanner.nextInt();

        iRet = digit.CountDigits(iValue);
        System.out.println("Number of Digits : " + iRet);
          
    }
}