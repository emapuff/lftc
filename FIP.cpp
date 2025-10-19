//
// Created by emato on 10/19/2025.
//

#include "FIP.h"
#include <iostream>
#include <fstream>
#include <iomanip>

FIP::FIP() {}

void FIP::addEntry(int codAtom, int pozitieTS, int linie) {
    entries.push_back(FIPEntry(codAtom, pozitieTS, linie));
}

const vector<FIPEntry>& FIP::getEntries() const {
    return entries;
}

void FIP::saveToFile(const string& filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cerr << "Eroare: Nu s-a putut deschide fișierul " << filename << endl;
        return;
    }

    file << "========================================\n";
    file << "FORMA INTERNĂ A PROGRAMULUI (FIP)\n";
    file << "========================================\n";
    file << "Cod Atom\tPozitie TS\tLinie\n";
    file << "----------------------------------------\n";

    for (const auto& entry : entries) {
        file << entry.codAtom << "\t\t";
        if (entry.pozitieTS == -1) {
            file << "-";
        } else {
            file << entry.pozitieTS;
        }
        file << "\t\t" << entry.linie << "\n";
    }

    file << "----------------------------------------\n";
    file << "Total intrări FIP: " << entries.size() << endl;

    file.close();
    cout << "FIP salvat în " << filename << endl;
}

void FIP::display() {
    cout << "\n========================================\n";
    cout << "FORMA INTERNĂ A PROGRAMULUI (FIP)\n";
    cout << "========================================\n";
    cout << "Cod Atom\tPozitie TS\tLinie\n";
    cout << "----------------------------------------\n";

    for (const auto& entry : entries) {
        cout << entry.codAtom << "\t\t";
        if (entry.pozitieTS == -1) {
            cout << "-";
        } else {
            cout << entry.pozitieTS;
        }
        cout << "\t\t" << entry.linie << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "Total intrări FIP: " << entries.size() << endl;
}

size_t FIP::size() const {
    return entries.size();
}