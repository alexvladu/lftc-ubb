#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <string>
#include <map>
using namespace std;
vector<string> states;
vector<string> alphabet;
map<pair<string, string>, vector<string>>G;
string startState;
vector<string> acceptStates;
void printMenu(){
    cout << "1. Load finite automatons from keyboard\n";
    cout << "2. Load finite automatons from file\n";
    cout << "3. Print loaded automatons\n";
    cout << "4. Check if a string is accepted by the automatons\n";
    cout << "5. Find the longest accepted prefix of a string\n";
    cout << "0. Exit program\n";
    cout << ">>";
}
void splitComma(const char buff[], string property, vector<string> &properties){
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
}
void initTransitions(char buff[], string property){
    string rez="";
    int ind=0;
    while(ind<strlen(buff) && rez!=property)
    {
        rez.push_back(buff[ind]);
        ind++;
    }
    while(ind<strlen(buff)){
        while(ind<strlen(buff) && buff[ind]==' ')
            ind++;
        char transition[300];
        int transitionSize=0;
        while(ind<strlen(buff) && buff[ind]!=' '){
            transition[transitionSize++]=buff[ind++];
        }
        transition[transitionSize]='\0';
        vector<string>path;
        splitComma(transition, "", path);
        for(int i=1; i<path.size()-1; i++){
            G[{path.at(0), path.at(path.size()-1)}].push_back(path[i]);
        }
    }
}
void initStartState(char buff[300], string property, string& start){
    int ind=0;
    string rez="";
    while(ind<strlen(buff) && rez!=property){
        rez.push_back(buff[ind]);
        ind++;
    }
    start="";
    while(ind<strlen(buff)){
        start.push_back(buff[ind]);
        ind++;
    }
}
void load(istream &in){
    char buff[300];

    in.getline(buff, 300);
    splitComma(buff, "States: ", states);

    in.getline(buff, 300);
    splitComma(buff, "Alphabet: ", alphabet);

    in.getline(buff, 300);
    initTransitions(buff, "Transitions: ");

    in.getline(buff, 300);
    initStartState(buff, "Start state: ", startState);

    in.getline(buff, 300);
    splitComma(buff, "Accept states: ", acceptStates);

    cout << "Finite automaton loaded successfully!\n";
}
void printAF()
{
    cout << "States: ";
    for(int i=0; i<states.size()-1; i++)
        cout << states[i] << ",";
    cout << states[states.size()-1] << "\n";

    cout << "Alphabet: ";
    for(int i=0; i<alphabet.size()-1; i++)
        cout << alphabet[i] << ",";
    cout << alphabet[alphabet.size()-1] << "\n";

    cout << "Transitions:\n";
    for(auto elem:G)
    {
        pair<string, string>states=elem.first;
        vector<string>transitions=elem.second;
        cout << states.first << ",";
        for(auto transition:transitions){
            cout << transition << ",";
        }
        cout << states.second << "\n";
    }

    cout << "Accept states:";
    for(int i=0; i<acceptStates.size()-1; i++)
        cout << acceptStates[i] << ",";
    cout << acceptStates[acceptStates.size()-1] << "\n";
}
int main()
{
    while(true){
        printMenu();
        int option;
        cin >> option;
        if(option==1){
            load(cin);
        }
        if(option==2){
            ifstream fin("files/inputA.txt");
            load(fin);
        }
        if(option==3){
            printAF();
        }
    }
    return 0;
}