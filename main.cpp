#include <iostream>
#include <string>
#include <cctype>
#include <stack>
#include <vector>
using namespace std;

int gute_prioritet(char op) {
    if (op == '*' || op == '#' || op == '$') return 3;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int main () {
    string exp;
    cout << "Gib den Ausdruck ein: " << endl;
    cin >> exp;
    int balance = 0;
    string var = "";

    for (int i = 0; i < exp.length(); i++) {
        char ch = exp[i];

        if (!isalnum(ch) && ch != '+' && ch != '-' && ch != '*' && ch != '(' && ch != ')' && ch != '.') {
            cout << "Fehler: Ungueltiges Zeichen '" << ch << "' ist nicht erlaubt!" << endl;
            return 0;
        }

        if (ch == '(') {
            balance++;
        }
        else if (ch == ')') {
            balance--;
            if (balance < 0) {
                cout << "Fehler: ueberfluessige Klammern" << endl;
                return 0;
            }
        }
        else if (isalpha(ch)){
            char lch = tolower(ch);
            if (var.find(lch) == -1) {
                var = var + lch;
            }
        }
    }
    if (balance != 0) {
        cout << "Fehler: Klammern nicht geschlossen" << endl;
        return 0;
    }

    double var_values[26] = {0};
    for (int i = 0; i < var.length(); i++) {
        char v = var[i];
        cout << "Geben Sie den Wert der Variablen ein " << v << ": ";
        cin >> var_values[v - 'a'];
    }

    vector<string> super_tokens;
    stack<string> mega_stack;
    bool expect_operand = true;

    for (int i = 0; i < exp.length(); i++) {
        char ch = exp[i];

        if (isspace(ch)) continue;

        if (isdigit(ch) || ch == '.') {
            string num_str = "";
            while (i < exp.length() && (isdigit(exp[i]) || exp[i] == '.')) {
                num_str += exp[i];
                i++;
            }
            i--;
            super_tokens.push_back(num_str);
            expect_operand = false;
        }
        else if (isalpha(ch)) {
            super_tokens.push_back(string(1, tolower(ch)));
            expect_operand = false;
        }
        else if ((ch == '+' || ch == '-') && i < exp.length() - 1 && exp[i + 1] == ch) {
            char internal_op = (ch == '+') ? '#' : '$';

            while (!mega_stack.empty() && gute_prioritet(mega_stack.top()[0]) >= gute_prioritet(internal_op)) {
                super_tokens.push_back(mega_stack.top());
                mega_stack.pop();
            }
            mega_stack.push(string(1, internal_op));
            i++;
            expect_operand = false;
        }
        else if (ch == '(') {
            mega_stack.push("(");
            expect_operand = true;
        }
        else if (ch == ')') {
            while (!mega_stack.empty() && mega_stack.top() != "(") {
                super_tokens.push_back(mega_stack.top());
                mega_stack.pop();
            }
            if (!mega_stack.empty()) {
                mega_stack.pop();
            }
            expect_operand = false;
        }
        else if (ch == '+' || ch == '-') {
            if (expect_operand) {
                if (ch == '-') {
                    super_tokens.push_back("0");
                    char bin_op = '-';
                    while (!mega_stack.empty() && gute_prioritet(mega_stack.top()[0]) >= gute_prioritet(bin_op)) {
                        super_tokens.push_back(mega_stack.top());
                        mega_stack.pop();
                    }
                    mega_stack.push(string(1, bin_op));
                }
                expect_operand = true;
            } else {
                while (!mega_stack.empty() && gute_prioritet(mega_stack.top()[0]) >= gute_prioritet(ch)) {
                    super_tokens.push_back(mega_stack.top());
                    mega_stack.pop();
                }
                mega_stack.push(string(1, ch));
                expect_operand = true;
            }
        }
        else if (ch == '*') {
            if (expect_operand) {
                cout << "Fehler: Ungueltiger Operator!" << endl;
                return 0;
            } else {
                if (i < exp.length() - 1 && exp[i + 1] == '*') {
                    cout << "Fehler: Zwei Multiplikationszeichen hintereinander ('**') sind nicht erlaubt!" << endl;
                    return 0;
                }
                while (!mega_stack.empty() && gute_prioritet(mega_stack.top()[0]) >= gute_prioritet(ch)) {
                    super_tokens.push_back(mega_stack.top());
                    mega_stack.pop();
                }
                mega_stack.push(string(1, ch));
                expect_operand = true;
            }
        }
    }

    while (!mega_stack.empty()) {
        super_tokens.push_back(mega_stack.top());
        mega_stack.pop();
    }

    cout << "Umgekehrte polnische Notation: ";
    for (const string& token : super_tokens) {
        cout << token << " ";
    }
    cout << endl;

    stack<double> kozak_stack;

    for (int i = 0; i < super_tokens.size(); i++) {
        string token = super_tokens[i];

        bool is_number = true;
        for (char c : token) {
            if (!isdigit(c) && c != '.') {
                is_number = false;
                break;
            }
        }

        if (is_number) {
            kozak_stack.push(stod(token));
        }
        else if (token.length() == 1 && isalpha(token[0])) {
            kozak_stack.push(var_values[token[0] - 'a']);
        }
        else if (token == "#" || token == "$") {
            if (i > 0 && isalpha(super_tokens[i - 1][0])) {
                char v = super_tokens[i - 1][0];
                if (token == "#") {
                    var_values[v - 'a']++;
                } else {
                    var_values[v - 'a']--;
                }
            }
        }
        else if (token == "+" || token == "-" || token == "*") {
            if (kozak_stack.size() < 2) {
                cout << "Fehler: Ungueltiger Ausdruck!" << endl;
                return 0;
            }
            double b = kozak_stack.top(); kozak_stack.pop();
            double a = kozak_stack.top(); kozak_stack.pop();

            double res = 0;
            if (token == "+") res = a + b;
            else if (token == "-") res = a - b;
            else if (token == "*") res = a * b;

            kozak_stack.push(res);
        }
    }

    if (!kozak_stack.empty()) {
        cout << "Ergebnis = " << kozak_stack.top() << endl;
    }

    return 0;
}