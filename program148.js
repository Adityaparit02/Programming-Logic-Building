function DisplayFactors(iNo)

{   console.log("------------------------------------------------")
    console.log("Factors of  : " , iNo)
    console.log("------------------------------------------------")
    for ( iCnt = 1 ; iCnt <= iNo/2 ; iCnt++)
    {
        if (iNo % iCnt == 0)
        {
            console.log(iCnt)
        }

    }
}

function main()
{
    DisplayFactors(12);
}

main();
