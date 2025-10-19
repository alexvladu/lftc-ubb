#include "TableOfSymbols.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>

TableOfSymbols::TableOfSymbols(const std::string& path) {
    std::ifstream fin(path);
    std::string symbol;
    int code=0;
    std::string signification;
    while (fin >> symbol >> signification) {
        dict[symbol] = {code, signification};
        codification[code]=symbol;
        code++;
    }
}

int TableOfSymbols::getCode(const std::string& symbol) {
    if(dict.count(symbol)<=0)
        return -1;
    return dict[symbol].first;
}

std::string TableOfSymbols::getSymbol(const int code)
{
    return codification[code];
}


std::string TableOfSymbols::getSignification(const std::string &symbol) {
    return dict[symbol].second;
}

std::vector<std::string> TableOfSymbols::getCodeList(){
    std::vector<std::string> rez;
    for(auto x:dict){
        rez.push_back(x.first);
    }
    sort(rez.begin(), rez.end(), [](std::string a, std::string b){
        return a>b;
    });
    return rez;
}