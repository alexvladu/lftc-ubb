#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

class AF{
private:
    vector<string> states;
    vector<string> alphabet;
    map<pair<string, string>, vector<string>> G;
    string startState;
    vector<string> acceptStates;
public:
    AF(vector<string> states, vector<string> alphabet,
       map<pair<string,string>, vector<string>> G, string startState,
       vector<string> acceptStates){
        this->states=states;
        this->alphabet=alphabet;
        this->G=G;
        this->startState=startState;
        this->acceptStates=acceptStates;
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

        cout << "Start state: " << startState << "\n";

        cout << "Accept states: ";
        for(int i=0; i<acceptStates.size()-1; i++)
            cout << acceptStates[i] << ",";
        cout << acceptStates[acceptStates.size()-1] << "\n";
    }

    string go(string currentState, string letter)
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

    bool accept(string sequence){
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

    string longestPrefix(string sequence){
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
};

class AFUtils{
    static AF readFromFile(const string &filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            throw runtime_error("Could not open file");
        }
    }

    static void splitComma(const char buff[], string property, vector<string> &properties){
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

    static void initTransitions(char buff[], string property, map<pair<string, string>, vector<string>> &G){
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

    static void initStartState(char buff[300], string property, string& start){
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

    static AF load(istream &in){
        vector<string> states;
        vector<string> alphabet;
        map<pair<string, string>, vector<string>> G;
        string startState;
        vector<string> acceptStates;

        char buff[300];

        in.getline(buff, 300);
        splitComma(buff, "States: ", states);

        in.getline(buff, 300);
        splitComma(buff, "Alphabet: ", alphabet);

        in.getline(buff, 300);
        initTransitions(buff, "Transitions: ", G);

        in.getline(buff, 300);
        initStartState(buff, "Start state: ", startState);

        in.getline(buff, 300);
        splitComma(buff, "Accept states: ", acceptStates);

        cout << "Finite automaton loaded successfully!\n";
    }


    static void printMenu(){
        cout << "1. Load finite automatons from keyboard\n";
        cout << "2. Load finite automatons from file\n";
        cout << "3. Print loaded automatons\n";
        cout << "4. Check if a string is accepted by the automatons\n";
        cout << "5. Find the longest accepted prefix of a string\n";
        cout << "0. Exit program\n";
        cout << ">>";
    }
}

int main()
{
    while(true){
        AFUtils::printMenu();
        int option;
        cin >> option;
        cin.ignore(); // Important pentru a consuma newline-ul rămas
        
        if(option == 0){
            cout << "Exiting program...\n";
            break;
        }
        
        if(option == 1){
            AF::load(cin);
        }
        
        if(option == 2){
            ifstream fin("files/inputA.txt");
            if(!fin.is_open()){
                cout << "Error opening file!\n";
            } else {
                AF::load(fin);
                fin.close();
            }
        }
        
        if(option == 3){
            if(AF::states.empty()){
                cout << "No automaton loaded!\n";
            } else {
                AF::printAF();
            }
        }
        
        if(option == 4){
            if(AF::states.empty()){
                cout << "No automaton loaded! Please load an automaton first.\n";
            } else {
                string sequence;
                cout << "Enter the sequence to check: ";
                getline(cin, sequence);
                
                cout << "\nProcessing sequence: \"" << sequence << "\"\n";
                cout << "Starting from state: '" << AF::startState << "'\n";
                cout << "-----------------------------------\n";
                
                bool acceptStatus=AF.prefixSequence(sequence);
                
                cout << "-----------------------------------\n";
                if(acceptStatus){
                    cout << "Result: ACCEPTED\n";
                } else {
                    cout << "Result: REJECTED\n";
                }
                cout << "\n";
            }
        }
        if(option == 5){
            if(AF::states.empty()){
                cout << "No automaton loaded! Please load an automaton first.\n";
            } else {
                string sequence;
                cout << "Enter the sequence to determine longest prefix accepted by AF: ";
                getline(cin, sequence);
                
                cout << "\nProcessing sequence: \"" << sequence << "\"\n";
                cout << "Starting from state: '" << AF::startState << "'\n";
                cout << "-----------------------------------\n";
                
                size_t len=0;
                string lastOk="";
                string sir="";
                for(auto ch:sequence){
                    lastOk.push_back(ch);
                    pair<int, bool>acceptStatus=AF::prefixSequence(lastOk);
                    if(acceptStatus.second)
                    {
                        len=max(len, lastOk.length());
                        sir=lastOk;
                    }
                }
                cout << "Longest prefix" << len << "\n";
                cout << "Longest prefix" << sir << "\n";
            }
        }
    }
    return 0;
}