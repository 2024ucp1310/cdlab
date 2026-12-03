#include <iostream>
#include <stack>
#include <string>
#include<iterator>
using namespace std;

char table[8][8] = {
    //   +    -    *    /    (    )    i    $
    { '>', '>', '<', '<', '<', '>', '<', '>' }, // +
    { '>', '>', '<', '<', '<', '>', '<', '>' }, // -
    { '>', '>', '>', '>', '<', '>', '<', '>' }, // *
    { '>', '>', '>', '>', '<', '>', '<', '>' }, // /
    { '<', '<', '<', '<', '<', '=', '<', ' ' }, // (
    { '>', '>', '>', '>', ' ', '>', ' ', '>' }, // )
    { '>', '>', '>', '>', ' ', '>', ' ', '>' }, // i
    { '<', '<', '<', '<', '<', ' ', '<', '=' }  // $
};

string symbols = "+-*/()i$";

int indexOf(char c) {
    if (c == '+') return 0;
    if (c == '-') return 1;
    if (c == '*') return 2;
    if (c == '/') return 3;
    if (c == '(') return 4;
    if (c == ')') return 5;
    if (c == 'i') return 6;
    return 7;   // $
}

bool isOperator(char c) {
    return c == '+' || c == '-' ||
           c == '*' || c == '/';
}

bool isTerminal(char c) {
    return c == '+' || c == '-' ||
           c == '*' || c == '/' ||
           c == '(' || c == ')' ||
           c == 'i' || c == '$';
}

void printTable() {
    cout << "\nOperator Precedence Table\n\n";

    cout << "    ";
    for (char c : symbols)
        cout << c << "   ";

    cout << "\n";

    for (int i = 0; i < 8; i++) {

        cout << symbols[i] << "   ";

        for (int j = 0; j < 8; j++) {
            cout << table[i][j] << "   ";
        }

        cout << endl;
    }
}

string convertExpression(string exp) {
    string result;

    for (int i = 0; i < exp.length(); i++) {

        char c = exp[i];

        // Identifier or number
        if (isalpha(c) || isdigit(c)) {

            result += 'i';

            // Skip remaining characters of identifier
            while (i + 1 < exp.length() &&
                   (isalnum(exp[i + 1]) || exp[i + 1] == '_')) {
                i++;
            }
        }

        // Operators
        else if (c == '+' || c == '-' ||
                 c == '*' || c == '/') {
            result += c;
        }

        // Parentheses
        else if (c == '(' || c == ')') {
            result += c;
        }
    }

    result += '$';

    return result;
}

char topTerminal(stack<char>& st) {

    stack<char> temp = st;

    while (!temp.empty()) {
        if (isTerminal(temp.top()))
            return temp.top();
        temp.pop();
    }

    return '$';
}

void printStack(stack<char> st) {

    string s;

    while (!st.empty()) {
        s = st.top() + s;
        st.pop();
    }

    cout << s;
}

bool reduce(stack<char>& st) {

    // E -> i
    if (!st.empty() && st.top() == 'i') {

        st.pop();
        st.push('E');

        return true;
    }

    // E -> (E)
    if (st.size() >= 3) {

        char a = st.top();
        st.pop();

        char b = st.top();
        st.pop();

        char c = st.top();
        st.pop();

        if (c == '(' && b == 'E' && a == ')') {

            st.push('E');

            return true;
        }

        st.push(c);
        st.push(b);
        st.push(a);
    }

    // E -> E op E
    if (st.size() >= 3) {

        char right = st.top();
        st.pop();

        char op = st.top();
        st.pop();

        char left = st.top();
        st.pop();

        if (left == 'E' &&
            right == 'E' &&
            isOperator(op)) {

            st.push('E');

            return true;
        }

        st.push(left);
        st.push(op);
        st.push(right);
    }

    return false;
}

bool parse(string expression) {

    string input = convertExpression(expression);

    stack<char> st;

    st.push('$');

    int pos = 0;

    cout << "\nParsing Steps\n";
    cout << "------------------------------------------------\n";
    cout << "Stack\t\tInput\t\tAction\n";
    cout << "------------------------------------------------\n";

    while (true) {

        char a = topTerminal(st);
        char b = input[pos];

        // ACCEPT
        if (a == '$' &&
            b == '$' &&
            st.size() == 2 &&
            st.top() == 'E') {

            printStack(st);

            cout << "\t\t"
                 << input.substr(pos)
                 << "\t\tACCEPT\n";

            return true;
        }

        int row = indexOf(a);
        int col = indexOf(b);

        char relation = table[row][col];

        // SHIFT
        if (relation == '<' || relation == '=') {

            printStack(st);

            cout << "\t\t"
                 << input.substr(pos)
                 << "\t\tSHIFT "
                 << b << endl;

            st.push(b);

            pos++;
        }

        // REDUCE
        else if (relation == '>') {

            printStack(st);

            cout << "\t\t"
                 << input.substr(pos)
                 << "\t\tREDUCE\n";

            if (!reduce(st))
                return false;
        }

        // ERROR
        else {

            printStack(st);

            cout << "\t\t"
                 << input.substr(pos)
                 << "\t\tERROR\n";

            return false;
        }
    }
}

int main() {

    printTable();

    string expression;

    cout << "\nEnter expression: ";
    cin >> expression;

    if (parse(expression))
        cout << "\nExpression is ACCEPTED.\n";
    else
        cout << "\nExpression is REJECTED.\n";

    return 0;
}