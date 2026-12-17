#ifndef LAB3_TRANSLATOR_TRANSLATOR_H
#define LAB3_TRANSLATOR_TRANSLATOR_H

#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include "tstack.h"
#include "token.h"
using namespace std;

class Translator {
    map<string, double> variables;  // сохраненные переменные имя -> значение

    // является ли имя известной функцией
    bool is_function(const string& name) const {
        return name == "sin" || name == "cos" || name == "tan" ||
               name == "exp" || name == "ln" || name == "sqrt";
    }

    // унарный ли оператор
    bool is_unary(const Token& t) const {
        return t.text == "u+" || t.text == "u-";
    }

    // приоритет оператора
    int priority(const Token& t) const {
        if (t.text == "+" || t.text == "-") {
            return 1;
        }
        if (t.text == "*" || t.text == "/") {
            return 2;
        }
        if (t.text == "u+" || t.text == "u-") {
            return 3;
        }
        if (t.text == "^") {
            return 4;
        }
        return 0;
    }

    // вычисление бинарной операции
    double apply_binary(const string& op, double a, double b) const {
        if (op == "+") {
            return a + b;
        }
        if (op == "-") {
            return a - b;
        }
        if (op == "*") {
            return a * b;
        }
        if (op == "/") {
            if (b == 0) {
                throw runtime_error("Деление на ноль");
            }
            return a / b;
        }
        if (op == "^") {
            return pow(a, b);
        }
        throw runtime_error("Неизвестный оператор: " + op);
    }

    // вычисление функции
    double apply_function(const string& name, double a) const {
        if (name == "sin") {
            return sin(a);
        }
        if (name == "cos") {
            return cos(a);
        }
        if (name == "tan") {
            return tan(a);
        }
        if (name == "exp") {
            return exp(a);
        }
        if (name == "ln") {
            if (a <= 0) {
                throw runtime_error("ln определён только для положительных чисел");
            }
            return log(a);
        }
        if (name == "sqrt") {
            if (a < 0) {
                throw runtime_error("sqrt определён только для неотрицательных чисел");
            }
            return sqrt(a);
        }
        throw runtime_error("Неизвестная функция: " + name);
    }

public:
    // 1. разбор строки на токены
    vector<Token> tokenize(const string& text) const {
        vector<Token> tokens;
        int n = text.size();
        int i = 0;
        int depth = 0; // количество открытых скобок
        bool expectOperand = true;  // ждём число, функцию или ( ?

        while (i < n) {
            char c = text[i];
            if (c == ' ' || c == '\t') {
                i++;
                continue;
            }

            // число
            if ((c >= '0' && c <= '9') || c == '.') {
                if (!expectOperand) {
                    throw runtime_error("Пропущен оператор перед числом (позиция " + to_string(i + 1) + ")");
                }
                int start = i;
                int dots = 0;
                int digits = 0;
                while (i < n && ((text[i] >= '0' && text[i] <= '9') || text[i] == '.')) {
                    if (text[i] == '.') {
                        dots++;
                    } else {
                        digits++;
                    }
                    i++;
                }
                string numberText = text.substr(start, i - start);
                if (dots > 1 || digits == 0) {
                    throw runtime_error("Некорректное число: " + numberText);
                }
                tokens.push_back(Token(NUMBER, stod(numberText)));
                expectOperand = false;
                continue;
            }

            // функция или константа
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                int start = i;
                string name = "";
                while (i < n && ((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A' && text[i] <= 'Z'))) {
                    char ch = text[i];
                    if (ch >= 'A' && ch <= 'Z') {
                        ch = ch - 'A' + 'a';
                    }
                    name += ch;
                    i++;
                }

                if (!expectOperand) {
                    throw runtime_error("Пропущен оператор перед '" + name + "' (позиция " + to_string(start + 1) + ")");
                }

                if (name == "pi") {
                    tokens.push_back(Token(NUMBER, 3.14159265358979323846));
                    expectOperand = false;
                } else if (name == "e") {
                    tokens.push_back(Token(NUMBER, 2.71828182845904523536));
                    expectOperand = false;
                } else if (is_function(name)) {
                    // после функции должна идти (
                    int j = i;
                    while (j < n && (text[j] == ' ' || text[j] == '\t')) {
                        j++;
                    }
                    if (j >= n || text[j] != '(') {
                        throw runtime_error("После функции " + name + " должна идти открывающая скобка");
                    }
                    tokens.push_back(Token(FUNCTION, 0, name));
                    // expectOperand остается true: дальше будет (
                } else {
                    // все остальное считаем именем переменной
                    tokens.push_back(Token(VARIABLE, 0, name));
                    expectOperand = false;
                }
                continue;
            }

            // открывающая скобка
            if (c == '(') {
                if (!expectOperand) {
                    throw runtime_error("Пропущен оператор перед '(' (позиция " + to_string(i + 1) + ")");
                }
                tokens.push_back(Token(LEFT_BRACKET));
                depth++;
                expectOperand = true;
                i++;
                continue;
            }

            // закрывающая скобка
            if (c == ')') {
                if (depth == 0) {
                    throw runtime_error("Лишняя закрывающая скобка (позиция " + to_string(i + 1) + ")");
                }
                if (expectOperand) {
                    throw runtime_error("Пропущен операнд перед ')' (позиция " + to_string(i + 1) + ")");
                }
                tokens.push_back(Token(RIGHT_BRACKET));
                depth--;
                expectOperand = false;
                i++;
                continue;
            }

            // плюс и минус унарные, если мы ждём операнд, иначе бинарные
            if (c == '+' || c == '-') {
                if (expectOperand) {
                    tokens.push_back(Token(OPERATOR, 0, string("u") + c));
                } else {
                    tokens.push_back(Token(OPERATOR, 0, string(1, c)));
                }
                expectOperand = true;
                i++;
                continue;
            }

            // умножение, деление, степень
            if (c == '*' || c == '/' || c == '^') {
                if (expectOperand) {
                    throw runtime_error(string("Пропущен операнд перед '") + c + "' (позиция " + to_string(i + 1) + ")");
                }
                tokens.push_back(Token(OPERATOR, 0, string(1, c)));
                expectOperand = true;
                i++;
                continue;
            }

            // все остальное - ошибка
            throw runtime_error("Недопустимый символ (позиция " + to_string(i + 1) + ")");
        }

        if (tokens.empty()) {
            throw runtime_error("Пустое выражение");
        }
        if (expectOperand) {
            throw runtime_error("Выражение не закончено: ожидается число, функция или '('");
        }
        if (depth > 0) {
            throw runtime_error("Не закрыта открывающая скобка");
        }
        return tokens;
    }

    // 2. перевод в польскую запись
    vector<Token> to_postfix(const vector<Token>& tokens) const {
        vector<Token> result; // выходная очередь
        TStack<Token> stack; // стек для операторов, функций и скобок

        for (int i = 0; i < (int)tokens.size(); i++) {
            Token t = tokens[i];

            if (t.type == NUMBER || t.type == VARIABLE) {
                // число или переменная сразу идёт в результат
                result.push_back(t);
            }
            else if (t.type == FUNCTION || t.type == LEFT_BRACKET) {
                // функции и ( кладём в стек
                stack.push(t);
            }
            else if (t.type == RIGHT_BRACKET) {
                // выталкиваем всё до (
                while (!stack.empty() && stack.top().type != LEFT_BRACKET) {
                    result.push_back(stack.top());
                    stack.pop();
                }
                if (stack.empty()) {
                    throw runtime_error("Скобки расставлены неверно");
                }
                stack.pop();  // убираем саму (, если перед скобкой стояла функция, она идёт в результат
                if (!stack.empty() && stack.top().type == FUNCTION) {
                    result.push_back(stack.top());
                    stack.pop();
                }
            }
            else {
                // оператор
                if (is_unary(t)) {
                    // унарный оператор стоит перед операндом, поэтому просто кладем в стек
                    stack.push(t);
                } else {
                    // выталкиваем операторы с большим приоритетом
                    while (!stack.empty() && stack.top().type == OPERATOR) {
                        int topPriority = priority(stack.top());
                        int curPriority = priority(t);
                        if (topPriority > curPriority || (topPriority == curPriority && t.text != "^")) {
                            result.push_back(stack.top());
                            stack.pop();
                        } else {
                            break;
                        }
                    }
                    stack.push(t);
                }
            }
        }

        // выталкиваем все, что осталось
        while (!stack.empty()) {
            if (stack.top().type == LEFT_BRACKET) {
                throw runtime_error("Не закрыта открывающая скобка");
            }
            result.push_back(stack.top());
            stack.pop();
        }
        return result;
    }

    // 3. вычисление по польской записи
    double calculate(const vector<Token>& postfix) const {
        TStack<double> stack;

        for (int i = 0; i < (int)postfix.size(); i++) {
            Token t = postfix[i];
            double result = 0;

            if (t.type == NUMBER) {
                stack.push(t.value);
                continue;
            }

            if (t.type == VARIABLE) {
                // ищем значение переменной
                map<string, double>::const_iterator it = variables.find(t.text);
                if (it == variables.end()) {
                    throw runtime_error("Неизвестная переменная: " + t.text);
                }
                stack.push(it->second);
                continue;
            }

            if (t.type == OPERATOR && is_unary(t)) {
                if (stack.empty()) {
                    throw runtime_error("Не хватает операнда для " + t.text);
                }
                double a = stack.top();
                stack.pop();
                if (t.text == "u-") {
                    result = -a;
                } else {
                    result = a;
                }
            }
            else if (t.type == OPERATOR) {
                if (stack.size() < 2) {
                    throw runtime_error("Не хватает операндов для " + t.text);
                }
                double b = stack.top();
                stack.pop();
                double a = stack.top();
                stack.pop();
                result = apply_binary(t.text, a, b);
            }
            else if (t.type == FUNCTION) {
                if (stack.empty()) {
                    throw runtime_error("Не хватает аргумента для " + t.text);
                }
                double a = stack.top();
                stack.pop();
                result = apply_function(t.text, a);
            }
            else {
                throw runtime_error("Скобки не должны попадать в польскую запись");
            }

            if (!isfinite(result)) {
                throw runtime_error("Операция не определена или результат слишком большой");
            }
            stack.push(result);
        }

        if (stack.size() != 1) {
            throw runtime_error("Некорректное выражение");
        }
        return stack.top();
    }

    // все три шага
    double evaluate(const string& text) const {
        vector<Token> tokens = tokenize(text);
        vector<Token> postfix = to_postfix(tokens);
        return calculate(postfix);
    }

    double execute(const string& line, string& postfixText) {
        int eq = line.find('=');

        // нет = - обычное выражение
        if (eq == (int)string::npos) {
            vector<Token> postfix = to_postfix(tokenize(line));
            postfixText = postfix_to_string(postfix);
            return calculate(postfix);
        }

        // есть = - слева должно быть только имя переменной
        string left = line.substr(0, eq);
        string right = line.substr(eq + 1);
        if (left.find_first_not_of(" \t") == string::npos) {
            throw runtime_error("Слева от '=' должно быть имя переменной");
        }
        vector<Token> leftTokens = tokenize(left);
        if (leftTokens.size() != 1 || leftTokens[0].type != VARIABLE) {
            throw runtime_error("Слева от '=' должно быть имя переменной");
        }

        vector<Token> postfix = to_postfix(tokenize(right));
        postfixText = postfix_to_string(postfix);
        double value = calculate(postfix);
        variables[leftTokens[0].text] = value; // сохраняем, только если нет ошибок
        return value;
    }

    // то же самое, но без польской записи
    double execute(const string& line) {
        string postfixText;
        return execute(line, postfixText);
    }

    // все сохраненные переменные
    const map<string, double>& get_variables() const {
        return variables;
    }

    // польская запись
    string postfix_to_string(const vector<Token>& postfix) const {
        ostringstream out;
        for (int i = 0; i < (int)postfix.size(); i++) {
            if (i > 0) {
                out << " ";
            }
            if (postfix[i].type == NUMBER) {
                out << postfix[i].value;
            } else {
                out << postfix[i].text;
            }
        }
        return out.str();
    }
};

#endif