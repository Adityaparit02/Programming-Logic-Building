import java.util.*;

class Digit
{
    public void DisplayDigits(int iNo)
    {
        int iDigit = 0;

        if (iNo < 0)
        {
            iNo = -iNo;
        }

        while(iNo != 0)
        {
            iDigit = iNo % 10;       
            iNo = iNo / 10;                     
            System.out.println(iDigit);       
        }
    }
}


class program125
{

    public static void main(String A[])
    {
        int iValue = 0;

        Digit digit = new Digit();
        Scanner scanner = new Scanner(System.in);
        System.out.println("Enter Number : ");
        iValue = scanner.nextInt();

        digit.DisplayDigits(iValue);
          
    }
}