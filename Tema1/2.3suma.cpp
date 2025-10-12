#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Introduce n:";
    cin >> n;
    int s=0;
    int i=1;
    while(i<=n)
    {
        int nr;
        if(i==1)
        {
            cout << "Citeste primul numar:";
            cin >> nr;
        }
        else{
            cout << "Citeste al " << i << "-lea numar:";
            cin >> nr;
        }
        i++;
        s+=nr;
    }
    cout << "Suma este " << s << "\n";
    return 0;
}