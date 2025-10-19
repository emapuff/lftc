//
// Created by emato on 10/13/2025.
//
#include "Token.h"
#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

LexicalAnalyzer::LexicalAnalyzer() {}

bool LexicalAnalyzer::isKeyWord(const string& word) {
    return word == "include" || word == "int" || word == "float" ||
           word == "char" || word == "void" || word == "struct" ||
           word == "if" || word == "else" || word == "while" ||
           word == "return" || word == "cin" || word == "cout";
}

int LexicalAnalyzer::getKeywordCode(const string& word) {
    if (word == "include") return KEYWORD_INCLUDE;
    if (word == "int") return KEYWORD_INT;
    if (word == "float") return KEYWORD_FLOAT;
    if (word == "char") return KEYWORD_CHAR;
    if (word == "void") return KEYWORD_VOID;
    if (word == "struct") return KEYWORD_STRUCT;
    if (word == "if") return KEYWORD_IF;
    if (word == "else") return KEYWORD_ELSE;
    if (word == "while") return KEYWORD_WHILE;
    if (word == "return") return KEYWORD_RETURN;
    if (word == "cin") return KEYWORD_CIN;
    if (word == "cout") return KEYWORD_COUT;
    return -1;
}

bool LexicalAnalyzer:: isOperator(const string& op) {
    return op == "+" || op == "-" || op == "*" || op == "/" ||
           op == "%" || op == "=" || op == ">" || op == "<" ||
           op == "==" || op == "!=" || op == ">=" || op == "<=" ||
           op == ">>" || op == "<<";
}

int LexicalAnalyzer::getOperatorCode(const string& op) {
    if (op == "+") return OP_PLUS;
    if (op == "-") return OP_MINUS;
    if (op == "*") return OP_MULT;
    if (op == "/") return OP_DIV;
    if (op == "%") return OP_MOD;
    if (op == "=") return OP_ASSIGN;
    if (op == ">") return OP_GT;
    if (op == "<") return OP_LT;
    if (op == "==") return OP_EQ;
    if (op == "!=") return OP_NEQ;
    if (op == ">=") return OP_GTE;
    if (op == "<=") return OP_LTE;
    if (op == ">>") return OP_INPUT;
    if (op == "<<") return OP_OUTPUT;
    return -1;
}

bool LexicalAnalyzer::isDelimiter(char c) {
    return c == '(' || c == ')' || c == '{' || c == '}' ||
           c == ';' || c == ',';
}

int LexicalAnalyzer::getDelimiterCode(char c) {
    if (c == '(') return DELIM_LPAREN;
    if (c == ')') return DELIM_RPAREN;
    if (c == '{') return DELIM_LBRACE;
    if (c == '}') return DELIM_RBRACE;
    if (c == ';') return DELIM_SEMICOLON;
    if (c == ',') return DELIM_COMMA;
    return -1;
}

bool LexicalAnalyzer::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool LexicalAnalyzer::isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool LexicalAnalyzer::isValidIdentifier(const string& id) {
    if (id.empty() || isDigit(id[0])) {
        return false;
    }

    for (char c : id) {
        if (!isLetter(c) && !isDigit(c)) {
            return false;
        }
    }

    return true;
}

bool LexicalAnalyzer::isValidConstant(const string& constant) {
    if (constant.empty()) return false;

    bool hasDecimalPoint = false;

    for (size_t i = 0; i < constant.length(); i++) {
        if (constant[i] == '.') {
            if (hasDecimalPoint) return false; // două puncte
            hasDecimalPoint = true;
        } else if (!isDigit(constant[i])) {
            return false;
        }
    }

    return true;
}

bool LexicalAnalyzer::analyze(const string& code) {
    int i = 0;
    int line = 1;
    int column = 1;
    int n = code.length();

    while (i < n) {
        int startColumn = column;

        if (isspace(code[i])) {
            if (code[i] == '\n') {
                line++;
                column = 1;
            } else {
                column++;
            }
            i++;
            continue;
        }

        if (i + 1 < n) {
            string twoChar = string() + code[i] + code[i + 1];
            if (isOperator(twoChar)) {
                fip.addEntry(getOperatorCode(twoChar), -1, line);
                i += 2;
                column += 2;
                continue;
            }
        }

        string oneChar = string() + code[i];
        if (isOperator(oneChar)) {
            fip.addEntry(getOperatorCode(oneChar), -1, line);
            i++;
            column++;
            continue;
        }

        if (isDelimiter(code[i])) {
            fip.addEntry(getDelimiterCode(code[i]), -1, line);
            i++;
            column++;
            continue;
        }

        if (code[i] == '#') {
            string directive;
            int startI = i;
            while (i < n && !isspace(code[i])) {
                directive += code[i];
                i++;
                column++;
            }
            if (directive == "#include") {
                fip.addEntry(KEYWORD_INCLUDE, -1, line);
            } else {
                addError("Necunoscuta: " + directive,
                         line, startColumn);
            }
            continue;
        }

        if (code[i] == '<') {
            string lib;
            int startI = i;
            while (i < n && code[i] != '>') {
                lib += code[i];
                i++;
                column++;
            }
            if (i < n) {
                lib += code[i++];
                column++;

                if (lib == "<iostream>" || lib == "<cmath>") {
                    int pos = symbolTable.insert(lib);
                    fip.addEntry(LIBRARY_NAME, pos, line);
                } else {
                    addError("Nume de librarie invalid: " + lib, line, startColumn);
                }
            } else {
                addError("Lipseste '>' pentru numele librariei", line, startColumn);
            }
            continue;
        }

        if (isDigit(code[i])) {
            string num;
            int startI = i;
            while (i < n && (isDigit(code[i]) || code[i] == '.')) {
                num += code[i];
                i++;
                column++;
            }

            if (isValidConstant(num)) {
                int pos = symbolTable.insert(num);
                fip.addEntry(CONSTANT, pos, line);
            } else {
                addError("Constantă invalidă: " + num, line, startColumn);
            }
            continue;
        }

        if (isLetter(code[i])) {
            string word;
            int startI = i;
            while (i < n && (isLetter(code[i]) || isDigit(code[i]))) {
                word += code[i];
                i++;
                column++;
            }

            if (isKeyWord(word)) {
                fip.addEntry(getKeywordCode(word), -1, line);
            } else if (isValidIdentifier(word)) {
                int pos = symbolTable.insert(word);
                fip.addEntry(IDENTIFIER, pos, line);
            } else {
                addError("Identificator invalid: " + word, line, startColumn);
            }
            continue;
        }

        addError(string("Caracter nerecunoscut: '") + code[i] + "'",
                 line, column);
        i++;
        column++;
    }

    return errors.empty();
}

void LexicalAnalyzer::saveFIP(const string& filename) {
    fip.saveToFile(filename);
}

void LexicalAnalyzer::saveTS(const string& filename) {
    symbolTable.saveToFile(filename);
}

void LexicalAnalyzer::saveErrors(const string& filename) {
    if (errors.empty()) {
        cout << "Nu exista erori de salvat." << endl;
        return;
    }

    ofstream file(filename);

    if (!file.is_open()) {
        cerr << "Eroare: Nu s-a putut deschide fisierul " << filename << endl;
        return;
    }

    file << "========================================\n";
    file << "ERORI LEXICALE\n";
    file << "========================================\n";

    for (const auto& error : errors) {
        file << "Linia " << error.line << ", Coloana " << error.column
             << ": " << error.message << "\n";
    }

    file << "========================================\n";
    file << "Total erori: " << errors.size() << endl;

    file.close();
    cout << "Erorile au fost salvate în " << filename << endl;
}

void LexicalAnalyzer::displayFIP() {
    fip.display();
}

void LexicalAnalyzer::displayTS() {
    symbolTable.display();
}

void LexicalAnalyzer::displayErrors() {
    if (errors.empty()) {
        cout << "\n✓ Nu au fost detectate erori lexicale!\n" << endl;
        return;
    }

    cout << "\n========================================\n";
    cout << "ERORI LEXICALE DETECTATE\n";
    cout << "========================================\n";

    for (const auto& error : errors) {
        cout << "Linia " << error.line << ", Coloana " << error.column
             << ": " << error.message << "\n";
    }

    cout << "========================================\n";
    cout << "Total erori: " << errors.size() << endl;
}

bool LexicalAnalyzer::hasErrors() const {
    return !errors.empty();
}

void LexicalAnalyzer::addError(const string &message, int line, int column) {
    errors.push_back(LexicalError(message, line, column));
}
