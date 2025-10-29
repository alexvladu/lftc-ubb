#ifndef FIP_H
#define FIP_H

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

struct FIPEntry {
    int codAtom;
    int pozitieTS;
};

class FIP {
public:
    void addEntry(int codAtom, int pozitieTS);

    void saveFIP(std::string outPath);

    void printFIP() {
        for (const auto& entry : fipEntries) {
            cout << std::setw(9) << entry.codAtom << " | " << std::setw(13) << (entry.pozitieTS != -1 ? std::to_string(entry.pozitieTS) : "-") << '\n';
        }
    }

private:
    std::vector<FIPEntry> fipEntries;
};


#endif