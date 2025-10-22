#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <string>
using namespace std;
void printMenu(){
    cout << "1. Load finite automatons from keyboard\n";
    cout << "2. Load finite automatons from file\n";
    cout << "3. Print loaded automatons\n";
    cout << "4. Check if a string is accepted by the automatons\n";
    cout << "5. Find the longest accepted prefix of a string\n";
    cout << "0. Exit program";
}
vector<string> states;
vector<string> alphabet;
void splitComma(char buff[], string property, vector<string> &properties){
    string rez="";
    int ind=0;
    while(ind<strlen(buff))
    {
        if(buff[ind]==','){
            properties.push_back(rez);
            rez="";
        }
        else{
            if(rez==property)
                rez="";
            rez.push_back(buff[ind]);
        }
        ind++;
    }
    properties.push_back(rez);
    for(auto x:properties){
        cout << x << "\n";
    }
}
void load(istream &in){
    char buff[300];

    in.getline(buff, 300);
    splitComma(buff, "States: ", states);

    in.getline(buff, 300);
    splitComma(buff, "Alphabet: ", alphabet);

}
int main()
{
    while(true){
        printMenu();
        int option;
        cin >> option;
        if(option==1){

        }
        if(option==2){
            ifstream fin("files/inputA.txt");
            load(fin);
        }
    }
    return 0;
}