#ifndef TABLEOFSYMBOLS_H
#define TABLEOFSYMBOLS_H

#include <map>
#include <string>
#include <utility>
#include <fstream>
#include <vector>

class TableOfSymbols {
private:
    std::map<std::string, std::pair<int, std::string>> dict;
    std::map<int, std::string> codification;

public:
    TableOfSymbols(const std::string& path);
    int getCode(const std::string& symbol);
    std::string getSignification(const std::string& symbol);
    std::vector<std::string> getCodeList();
    std::string getSymbol(const int code);

};

#endif