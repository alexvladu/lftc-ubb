#ifndef AF_H
#define Af_H

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <istream>
#include <string>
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
       vector<string> acceptStates);
        

    void printAF();

    string go(string currentState, string letter);
    

    bool accept(string sequence);

    string longestPrefix(string sequence);
};


class AFUtils{
public:
    static AF* readFromFile(const string &filename);

    static void splitComma(const char buff[], string property, vector<string> &properties);

    static void initTransitions(char buff[], string property, map<pair<string, string>, vector<string>> &G);

    static void initStartState(char buff[300], string property, string& start);

    static AF* load(istream &in);

    static void printMenu();
};

#endif