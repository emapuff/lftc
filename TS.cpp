//
// Created by emato on 10/19/2025.
//

#include "TS.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <functional>

using namespace std;
SymbolTable::SymbolTable() : root(nullptr), nextPosition(1) {}

SymbolTable::~SymbolTable() {
    destroyTree(root);
}

void SymbolTable::destroyTree(BSTNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

BSTNode* SymbolTable::insertHelper(BSTNode* node, const string& symbol, int& position) {
    if (node == nullptr) {
        position = nextPosition++;
        orderedSymbols.push_back(symbol);
        return new BSTNode(symbol, position);
    }

    if (symbol < node->symbol) {
        node->left = insertHelper(node->left, symbol, position);
    } else if (symbol > node->symbol) {
        node->right = insertHelper(node->right, symbol, position);
    } else {
        position = node->position;
    }

    return node;
}

int SymbolTable::insert(const string& symbol) {
    int position = search(symbol);

    if (position != -1) {
        return position;
    }

    root = insertHelper(root, symbol, position);
    return position;
}

int SymbolTable::searchHelper(BSTNode* node, const string& symbol) {
    if (node == nullptr) {
        return -1;
    }

    if (symbol == node->symbol) {
        return node->position;
    } else if (symbol < node->symbol) {
        return searchHelper(node->left, symbol);
    } else {
        return searchHelper(node->right, symbol);
    }
}

int SymbolTable::search(const string& symbol) {
    return searchHelper(root, symbol);
}

void SymbolTable::inorderHelper(BSTNode* node, vector<string>& result) {
    if (node) {
        inorderHelper(node->left, result);
        result.push_back(node->symbol);
        inorderHelper(node->right, result);
    }
}

vector<string> SymbolTable::getOrderedSymbols() {
    vector<string> result;
    inorderHelper(root, result);
    return result;
}

void SymbolTable::saveToFile(const string& filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cerr << "Eroare: Nu s-a putut deschide fișierul " << filename << endl;
        return;
    }

    file << "========================================\n";
    file << "TABELA DE SIMBOLURI (TS)\n";
    file << "========================================\n";
    file << "Pozitie\tSimbol\n";
    file << "----------------------------------------\n";

    vector<string> symbols = getOrderedSymbols();

    map<string, int> positionMap;
    function<void(BSTNode*)> fillMap = [&](BSTNode* node) {
        if (node) {
            fillMap(node->left);
            positionMap[node->symbol] = node->position;
            fillMap(node->right);
        }
    };
    fillMap(root);

    for (const auto& symbol : symbols) {
        int pos = positionMap[symbol];
        file << pos << "\t" << symbol << "\n";
    }

    file << "----------------------------------------\n";
    file << "Total simboluri: " << symbols.size() << endl;

    file.close();
    cout << "TS salvată în " << filename << endl;
}

void SymbolTable::display() {
    cout << "\n========================================\n";
    cout << "TABELA DE SIMBOLURI (TS)\n";
    cout << "========================================\n";
    cout << "Pozitie\tSimbol\n";
    cout << "----------------------------------------\n";

    vector<string> symbols = getOrderedSymbols();
    map<string, int> positionMap;

    function<void(BSTNode*)> fillMap = [&](BSTNode* node) {
        if (node) {
            fillMap(node->left);
            positionMap[node->symbol] = node->position;
            fillMap(node->right);
        }
    };
    fillMap(root);

    for (const auto& symbol : symbols) {
        int pos = positionMap[symbol];
        cout << pos << "\t" << symbol << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "Total simboluri: " << symbols.size() << endl;
}