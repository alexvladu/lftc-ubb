#include <iostream>
#include "TableOfSymbols.h"
#include "TS.h"
#include "FIP.h"
#include "AF.h"
using namespace std;

TableOfSymbols *tableOfSymbols;
TS *ts;
FIP *fip;

AF* integerNumber;
AF* realNumber;
AF* identifier;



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
string detectAtom(string str, int positon)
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

int counterEndLines(string str, int pos)
{
    int cnt=0;
    for(int i=0; i<=pos; i++)
        if(str[i]=='\n')
            cnt++;
    return cnt;
}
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
        else if(code<0 && (str[ind]==' ' || str[ind]=='\n' || str[ind]=='\t'))
        {
            ind++;
        }
        else if(code<0)
        {
            string atom=detectAtom(str, ind);
            if(integerNumber->accept(atom) || realNumber->accept(atom) || identifier->accept(atom))
            {
                atoms.push_back(atom);
                ind+=atom.length();
            }
            else{
                int line=counterEndLines(str, ind);
                cerr<<"Lexical error at line "<<line+1<<": invalid token '"+atom+"'.\n";
                throw runtime_error("Lexical error");
            }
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
    tableOfSymbols= new TableOfSymbols("Analyzerdata/table_of_symbols.txt");
    ts = new TS();
    fip = new FIP();
    integerNumber = AFUtils::readFromFile("AFdata/integers.txt");
    realNumber = AFUtils::readFromFile("AFdata/reals.txt");
    identifier = AFUtils::readFromFile("AFdata/identifiers.txt");

    ifstream fin("sourceCode.txt");
    stringstream buffer;
    buffer << fin.rdbuf();
    string code = buffer.str();

    try{
        lexicalAnalyzer(code);
    }
    catch (const std::runtime_error& e){
        return -1;
    }

    atoms=trimAtoms();
    atoms=filterAtoms();

    for(auto x:atoms){
        int code=tableOfSymbols->getCode(x);
        if(code==-1)
            ts->insert(x);
    }
    ts->saveTS("OutputData/ts.out");
    for(int i=0; i<atoms.size(); i++)
    {
        int indexTS=ts->search(atoms[i]);
        fip->addEntry(tableOfSymbols->getCode(atoms[i]), indexTS);
    }
    fip->saveFIP("OutputData/fip.out");
    cout << "Lexical analysis completed successfully!\n";
    return 0;
}