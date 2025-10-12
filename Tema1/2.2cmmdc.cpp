#include <iostream>
using namespace std;
int main() {
    int a, b;
    cout << "Introduceti a:";
    cin >> a;
    cout << "Introduceti b:";
    cin >> b;
    while(b)
    {
        int r=a%b;
        a=b;
        b=r;
    }
    cout << a << "\n";
    return 0;
}