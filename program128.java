import java.util.*;

class Digit
{
    int  SumDigits(int iNo)
    {
        int iDigit = 0;
        int iSum = 0;

        if (iNo < 0)
        {
            iNo = -iNo;
        }

        while(iNo != 0)
        {
            iDigit = iNo % 10;  
            iSum = iSum + iDigit;  
            iNo = iNo / 10;                       
                 
        }
        return  iSum;
    }
}


class program128
{

    public static void main(String A[])
    {
        int iValue = 0;
        int iRet = 0;

        Digit digit = new Digit();
        Scanner scanner = new Scanner(System.in);
        System.out.println("Enter Number : ");
        iValue = scanner.nextInt();

        iRet = digit.SumDigits(iValue);
        System.out.println("Addition of Digits : " + iRet);
          
    }
}