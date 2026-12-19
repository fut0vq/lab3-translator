#include <iostream>
#include <iomanip>
#include <string>
#include "translator.h"
using namespace std;

int main() {
    Translator translator;

    cout << "Транслятор арифметических выражений" << endl;
    cout << "поддерживает: + - * / ^, скобки, унарный минус," << endl;
    cout << "функции sin cos tan exp ln sqrt, константы pi, e, " << endl;
    cout << "есть возможность присваивания значений переменным." << endl;
    cout << "vars - показать переменные" << endl;
    cout << "для выхода введите exit" << endl;

    string line;
    while (true) {
        cout << endl << "> ";
        if (!getline(cin, line)) {
            break;
        }
        if (line == "exit") {
            break;
        }

        if (line == "vars") {
            const map<string, double>& vars = translator.get_variables();
            if (vars.empty()) {
                cout << "Переменных нет" << endl;
            }
            for (map<string, double>::const_iterator it = vars.begin(); it != vars.end(); ++it) {
                cout << it->first << " = " << setprecision(10) << it->second << endl;
            }
            continue;
        }

        try {
            string postfixText;
            double result = translator.execute(line, postfixText);

            if (line.find('=') != string::npos) {
                cout << "Значение сохранено" << endl;
            } else {
                cout << setprecision(10) << result << endl;
            }
        }
        catch (const runtime_error& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }
    return 0;
}