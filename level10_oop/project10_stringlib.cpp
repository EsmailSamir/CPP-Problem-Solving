#include "../MyStringLib.h"
int main()
{
    clsString String1;
    clsString String2;
    String1.SetText("Esmail Samir");
    String2.SetText("Lila Ahmed");

    cout << "String1 = " << String1.GetText()
         << "\nNumber Of Words In String1= " << String1.CountWords()
         << "\nString2 = " << String2.GetText()
         << "\nNumber Of Words In String2= " << String2.CountWords()
         << "\nNumber Of Words In String \"Ali Gamal\" = "
         << clsString::CountWords("Ali Gamal")
         << "\nNumber Of Words In String \"Ali Gamal\" = "
         << String1.CountWords("Ali Gamal")
         << "\nFirst LowerCase = " << String1.ConvertFirstLetterToLowerCase()
         << "\nString1= " << String1.GetText();

    return 0;
}