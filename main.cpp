#include <iostream>
#include <fstream>
#include "Token.h"

using namespace std;

int main() {
    cout << "========================================\n";
    cout << "   ANALIZOR LEXICAL\n";
    cout << "========================================\n\n";

    ifstream file("data.txt");

    if (!file.is_open()) {
        cerr << "EROARE: Nu s-a putut deschide fisierul \n";
        return 1;
    }

    string code((istreambuf_iterator<char>(file)),
                istreambuf_iterator<char>());
    file.close();

    if (code.empty()) {
        cerr << "EROARE: Fisierul este gol!\n";
        return 1;
    }

    cout << " Cod sursa citit cu succes!\n";
    cout << "  Dimensiune: " << code.length() << " caractere\n\n";

    LexicalAnalyzer analyzer;

    cout << "Inițiere analiza lexicala...\n\n";

    bool success = analyzer.analyze(code);

    if (success) {
        cout << "========================================\n";
        cout << "✓ ANALIZA COMPLETĂ CU SUCCES!\n";
        cout << "========================================\n\n";

        analyzer.displayFIP();
        cout << endl;

        analyzer.displayTS();
    }
}