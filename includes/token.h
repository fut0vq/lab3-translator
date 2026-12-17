#ifndef LAB3_TRANSLATOR_TOKEN_H
#define LAB3_TRANSLATOR_TOKEN_H

#include <string>
using namespace std;

// Какие бывают токены
enum TokenType {
    NUMBER,         // число
    VARIABLE,       // переменная (имя хранится в text)
    OPERATOR,       // + - * / ^ и унарные плюс и минус
    FUNCTION,       // sin cos tan exp ln sqrt
    LEFT_BRACKET,   // (
    RIGHT_BRACKET   // )
};

struct Token {
    TokenType type;  // тип токена
    double value;    // значение (только для чисел)
    string text;     // запись оператора или функции: "+", "-", "u-", "sin" ...
    // для переменной - её имя
    // унарный плюс и минус записываются как "u+" и "u-"

    Token(TokenType type = NUMBER, double value = 0, string text = "") {
        this->type = type;
        this->value = value;
        this->text = text;
    }
};

#endif