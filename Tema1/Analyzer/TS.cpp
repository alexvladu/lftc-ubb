#include <string>
#include "TS.h"

TS::TS() {

}

void TS::insert(const std::string& atom) {
    int index = 0;

    if (arbore.empty()) {
        arbore.push_back({nextPozitie++, atom});
        return;
    }

    while (index < arbore.size()) {
        if (arbore[index].atomLexical.empty()) {
            arbore[index] = {nextPozitie++, atom};
            return;
        } else if (arbore[index].atomLexical == atom) {
            return;
        } else if (atom < arbore[index].atomLexical) {
            int leftChildIndex = 2 * index + 1;
            if (arbore[index].leftLink == -1) {
                arbore[index].leftLink = nextPozitie;
            }
            if (leftChildIndex >= arbore.size()) arbore.resize(leftChildIndex + 1);
            index = leftChildIndex;
        } else {
            int rightChildIndex = 2 * index + 2;
            if (arbore[index].rightLink == -1) {
                arbore[index].rightLink = nextPozitie;
            }
            if (rightChildIndex >= arbore.size()) arbore.resize(rightChildIndex + 1);
            index = rightChildIndex;
        }
    }
}

int TS::search(const std::string& atom) {
    int index = 0;
    while (index < arbore.size() && !arbore[index].atomLexical.empty()) {
        if (arbore[index].atomLexical == atom) {
            return arbore[index].pozitie;
        } else if (atom < arbore[index].atomLexical) {
            index = 2 * index + 1;
        } else {
            index = 2 * index + 2;
        }
    }
    return -1;
}

void TS::inorderTraversal(int index, std::vector<AtomEntry>& result) {
    if (index >= arbore.size() || arbore[index].atomLexical.empty()) return;

    inorderTraversal(2 * index + 1, result);
    result.push_back(arbore[index]);
    inorderTraversal(2 * index + 2, result);
}

void TS::saveTS(std::string outPath) {

    std::ofstream outFile(outPath);
    vector<AtomEntry> sortedArbore;
    inorderTraversal(0, sortedArbore);

    outFile << "pozitie, atomLexical\n";
    for (const auto& entry : sortedArbore) {
        outFile << entry.pozitie << "  " << entry.atomLexical << "\n";
    }
}