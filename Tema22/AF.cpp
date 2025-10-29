#include "AF.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

AF::AF(vector<string> states, vector<string> alphabet,
    map<pair<string,string>, vector<string>> G, string startState,
    vector<string> acceptStates) : states(states), alphabet(alphabet), G(G), startState(startState), acceptStates(acceptStates){}

void AF::printAF()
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

    cout << "Start state: " << startState << "\n";

    cout << "Accept states: ";
    for(int i=0; i<acceptStates.size()-1; i++)
        cout << acceptStates[i] << ",";
    cout << acceptStates[acceptStates.size()-1] << "\n";
}

string AF::go(string currentState, string letter)
{
    for(auto elem:G)
    {
        pair<string, string>states=elem.first;
        vector<string>transitions=elem.second;
        for(auto transition:transitions){
            if(currentState==states.first && transition==letter){
                return states.second;
            }
        }
    }
    throw std::runtime_error("imposibile");
}

bool AF::accept(string sequence){
    string state=startState;
    int cnt=0;
    for(auto x:sequence)
    {
        try{
            string letter="";
            letter.push_back(x);
            state=go(state, letter);
            cnt++;
        }
        catch(const std::runtime_error& e){
            return 0;
        }
    }
    for(auto x:acceptStates)
        if(state==x)
            return 1;
    return 0;
}

string AF::longestPrefix(string sequence){
    size_t len=0;
    string lastOk="";
    string sir="";
    for(auto ch:sequence){
        lastOk.push_back(ch);
        bool acceptStatus=accept(lastOk);
        if(acceptStatus)
        {
            len=max(len, lastOk.length());
            sir=lastOk;
        }
    }
    return sir;
}

AF* AFUtils::readFromFile(const string &filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        throw runtime_error("Could not open file");
    }
    AF* af = AFUtils::load(fin);
    fin.close();
    return af;
}

void AFUtils::splitComma(const char buff[], string property, vector<string> &properties){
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

void AFUtils::initTransitions(char buff[], string property, map<pair<string, string>, vector<string>> &G){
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
        char transition[3000];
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

void AFUtils::initStartState(char buff[3000], string property, string& start){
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

AF* AFUtils::load(istream &in){
    vector<string> states;
    vector<string> alphabet;
    map<pair<string, string>, vector<string>> G;
    string startState;
    vector<string> acceptStates;

    char buff[3000];

    in.getline(buff, 3000);
    splitComma(buff, "States: ", states);

    in.getline(buff, 3000);
    splitComma(buff, "Alphabet: ", alphabet);

    in.getline(buff, 3000);
    initTransitions(buff, "Transitions: ", G);

    in.getline(buff, 3000);
    initStartState(buff, "Start state: ", startState);

    in.getline(buff, 3000);
    splitComma(buff, "Accept states: ", acceptStates);

    return new AF(states, alphabet, G, startState, acceptStates);
}

void AFUtils::printMenu(){
    cout << "1. Load finite automatons from keyboard\n";
    cout << "2. Load finite automatons from file\n";
    cout << "3. Print loaded automatons\n";
    cout << "4. Check if a string is accepted by the automatons\n";
    cout << "5. Find the longest accepted prefix of a string\n";
    cout << "0. Exit program\n";
    cout << ">>";
}