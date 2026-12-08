#include "../clsDeveloper.h"
using namespace std;
// MainProgrammingLanguage
int main()
{
    clsDeveloper Developer1("217200", "Esmail", "Samir",
                            "ismaelsamer11@gmail.com", "01152735283",
                            "Software Engineer", 50000, "Engineering", "C++");
    Developer1.PrintInfo();
    Developer1.SendEmail("Hi", "How Are You");
    Developer1.SendSMS("Hello I'm Here");
    return 0;
}