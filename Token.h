//
// Created by emato on 10/13/2025.
//

#ifndef LABONE_TOKEN_H
#define LABONE_TOKEN_H

#include <string>
#include <vector>
#include "TS.h"
#include "FIP.h"

using namespace std;

enum TokenCode {

    KEYWORD_INCLUDE = 1,
    KEYWORD_INT = 2,
    KEYWORD_FLOAT = 3,
    KEYWORD_CHAR = 4,
    KEYWORD_VOID = 5,
    KEYWORD_STRUCT = 6,
    KEYWORD_IF = 7,
    KEYWORD_ELSE = 8,
    KEYWORD_WHILE = 9,
    KEYWORD_RETURN = 10,
    KEYWORD_CIN = 11,
    KEYWORD_COUT = 12,


    OP_PLUS = 20,
    OP_MINUS = 21,
    OP_MULT = 22,
    OP_DIV = 23,
    OP_MOD = 24,
    OP_ASSIGN = 25,
    OP_GT = 26,
    OP_LT = 27,
    OP_EQ = 28,
    OP_NEQ = 29,
    OP_GTE = 30,
    OP_LTE = 31,
    OP_INPUT = 32,  // >>
    OP_OUTPUT = 33, // <<


    DELIM_LPAREN = 40,
    DELIM_RPAREN = 41,
    DELIM_LBRACE = 42,
    DELIM_RBRACE = 43,
    DELIM_SEMICOLON = 44,
    DELIM_COMMA = 45,


    IDENTIFIER = 50,
    CONSTANT = 51,
    LIBRARY_NAME = 52
};

struct Atom {
    string atomLexical;
    int codAtom;
    int line;
};

struct LexicalError{
    string message;
    int line;
    int column;
    LexicalError(const string& msg, int lin, int col)
            : message(msg), line(lin), column(col) {}


};


class LexicalAnalyzer{
private:

    SymbolTable symbolTable;
    FIP fip;
    vector<LexicalError> errors;

    bool isKeyWord(const string& word);
    bool isOperator(const string& op);
    bool isDelimiter(char c);
    bool isDigit(char c);
    bool isLetter(char c);
    int getKeywordCode(const string& word);
    int getOperatorCode(const string& op);
    int getDelimiterCode(char c);

    bool isValidIdentifier(const string& id);
    bool isValidConstant(const string& constant);

    void addError(const string& message, int line, int column);

public:
    LexicalAnalyzer();

    bool analyze(const string& code);

    void saveFIP(const string& filename);
    void saveTS(const string& filename);
    void saveErrors(const string& filename);

    void displayFIP();
    void displayTS();
    void displayErrors();

    bool hasErrors() const;
};

#endif //LABONE_TOKEN_H
