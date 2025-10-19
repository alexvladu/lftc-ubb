#include <iostream>
#include "TableOfSymbols.h"
#include "TS.h"
#include "FIP.h"
using namespace std;

TableOfSymbols *tableOfSymbols= new TableOfSymbols("data/table_of_symbols.txt");
TS *ts = new TS();
FIP *fip = new FIP();


int detectSymbolCode(string input, int position)
{
    for(auto x:tableOfSymbols->getCodeList()){
        string str="";
        for(int i=0; i<x.length() && position+i<input.size(); i++)
            str+=input[position+i];
        if(str==x)
            return tableOfSymbols->getCode(x);
    }
    return -1;
}
string detectId(string str, int positon)
{
    string rez="";
    while(detectSymbolCode(str, positon)<=0)
    {
        if(str[positon]==' ')
            return rez;
        rez.push_back(str[positon]);
        positon++;
    }
    return rez;
}

vector<string> atoms;

void lexicalAnalyzer(string str)
{
    int ind=0;
    while(ind<str.length())
    {
        int code=detectSymbolCode(str, ind);
        if(code>=0)
        {
            string symbol=tableOfSymbols->getSymbol(code);
            atoms.push_back(symbol);
            ind+=symbol.size();
        }
        else if(code<0 && str[ind]==' ')
        {
            ind++;
        }
        else if(code<0)
        {
            string id=detectId(str, ind);
            atoms.push_back(id);
            ind+=id.length();
        }
    }
}

string trim(string x){
    string newX="";
    for(auto ch:x)
        if(ch!=' ' && ch!='\n')
            newX.push_back(ch);
    return newX;
}

vector<string> trimAtoms(){
    vector<string>newAtoms;
    for(auto x:atoms){
        newAtoms.push_back(trim(x));
    }
    return newAtoms;
}

vector<string> filterAtoms(){
    vector<string>newAtoms;
    for(auto x:atoms)
        if(x.size()>0)
            newAtoms.push_back(x);
    return newAtoms;
}

int main()
{
    tableOfSymbols= new TableOfSymbols("data/table_of_symbols.txt");
    ts = new TS();
    fip = new FIP();


    ifstream fin("sourceCode.txt");
    stringstream buffer;
    buffer << fin.rdbuf();
    string code = buffer.str();
    lexicalAnalyzer(code);

    atoms=trimAtoms();
    atoms=filterAtoms();

    for(auto x:atoms){
        int code=tableOfSymbols->getCode(x);
        if(code==-1)
            ts->insert(x);
    }
    ts->saveTS("data/ts.out");
    for(int i=0; i<atoms.size(); i++)
    {
        int indexTS=ts->search(atoms[i]);
        fip->addEntry(tableOfSymbols->getCode(atoms[i]), indexTS);
    }
    fip->saveFIP("data/fip.out");
    return 0;
}