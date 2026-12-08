#include <iostream>
#include "../clsBankClient.h"
using namespace std;
int main()
{
    clsBankClient client1 = clsBankClient::Find("A101");
    client1.Print();
    cout << client1.IsEmpty();
    
    clsBankClient client2 = clsBankClient::Find("A101", "1234");
    client2.Print();
    cout << !(client2.IsEmpty());
    return 0;
}