//
// Created by emato on 10/19/2025.
//

#ifndef LABONE_TS_H
#define LABONE_TS_H

#include <string>
#include <vector>
#include <map>

using namespace std;

struct BSTNode {
    string symbol;
    int position;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const string& sym, int pos)
            : symbol(sym), position(pos), left(nullptr), right(nullptr) {}
};


class SymbolTable {
private:
    BSTNode* root;
    int nextPosition;
    vector<string> orderedSymbols;


    BSTNode* insertHelper(BSTNode* node, const string& symbol, int& position);
    int searchHelper(BSTNode* node, const string& symbol);
    void inorderHelper(BSTNode* node, vector<string>& result);
    void destroyTree(BSTNode* node);

public:
    SymbolTable();
    ~SymbolTable();


    int insert(const string& symbol);

    int search(const string& symbol);

    vector<string> getOrderedSymbols();

    void saveToFile(const string& filename);

    void display();
};


#endif //LABONE_TS_H
