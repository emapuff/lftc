//
// Created by emato on 10/19/2025.
//

#ifndef LABONE_FIP_H
#define LABONE_FIP_H


#include <vector>
#include <string>

using namespace std;


struct FIPEntry {
    int codAtom;
    int pozitieTS;
    int linie;

    FIPEntry(int cod, int poz, int lin)
            : codAtom(cod), pozitieTS(poz), linie(lin) {}
};

class FIP {
private:
    vector<FIPEntry> entries;

public:
    FIP();
    void addEntry(int codAtom, int pozitieTS, int linie);
    const vector<FIPEntry>& getEntries() const;
    void saveToFile(const string& filename);
    void display();
    size_t size() const;
};


#endif //LABONE_FIP_H
