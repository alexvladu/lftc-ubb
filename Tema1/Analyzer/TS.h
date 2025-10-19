#ifndef TS_H
#define TS_H

#include <iostream>
#include <fstream>
#include <algorithm>
#include <utility>
#include <string>
#include <cctype>
#include <vector>
#include <memory>
#include <map>
#include <sstream>
#include <set>
#include <iomanip>

using namespace std;

struct AtomEntry {
    int pozitie;
    std::string atomLexical;
    int leftLink = -1;
    int rightLink = -1;
};

class TS {
public:
    TS();

    int search(const std::string& atom);
    void insert(const std::string& atom);
    void saveTS(std::string outPath);
    void inorderTraversal(int index, std::vector<AtomEntry>& result);

private:
    vector<AtomEntry> arbore;
    int nextPozitie = 0;
};

void insert(const std::string& atom);

int search(const std::string& atom);

void saveTS(std::ofstream& outFile);

#endif