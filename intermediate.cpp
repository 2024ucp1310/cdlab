#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

// A quadruple explicitly stores the destination of each operation.
struct Quadruple {
    string op, arg1, arg2, result;
};

// A triple uses its row number as the result identifier, so it needs no
// separate result field.
struct Triple {
    string op, arg1, arg2;
};

// Tokens from the input and the intermediate-code forms built by the parser.
vector<string> tokens;
vector<Quadruple> quads;
vector<Triple> triples;
// Associates each temporary name with the triple row that computes it.
vector<pair<string, int>> tempIndex;

// Current parser position and the next temporary number to generate.
int pos = 0, tempCount = 1;

// Return a unique temporary variable name for an intermediate result.
string newTemp() {
    return "t" + to_string(tempCount++);
}

// Convert a temporary operand into its triple-row reference. Identifiers and
// constants are kept as-is because they were not produced by a triple.
string tripleOperand(string value) {
    for (const auto& item : tempIndex) {
        if (item.first == value)
            return "(" + to_string(item.second) + ")";
    }
    return value;
}

// Append an operation to both representations. Remember the triple row for
// the result so any later operation can refer to it by index.
void addOperation(string op, string left, string right, string result) {
    quads.push_back({op, left, right, result});

    int index = triples.size();
    triples.push_back({
        op, tripleOperand(left), tripleOperand(right)
    });

    tempIndex.push_back({result, index});
}

// Split the source expression into tokens and append "$" as an end marker.
void tokenize(const string& s) {
    tokens.clear();

    for (size_t i = 0; i < s.size();) {
        if (isspace(static_cast<unsigned char>(s[i]))) {
            i++;
        }
        else if (isalnum(static_cast<unsigned char>(s[i])) || s[i] == '_') {
            string tok;

            while (i < s.size() &&
                   (isalnum(static_cast<unsigned char>(s[i])) || s[i] == '_')) {
                tok += s[i++];
            }

            tokens.push_back(tok);
        }
        else if (string("+-*/^()=").find(s[i]) != string::npos) {
            tokens.push_back(string(1, s[i++]));
        }
        else {
            throw string("Invalid character: ") + s[i];
        }
    }

    tokens.push_back("$");
}

// Consume the next token when it matches the requested symbol or text.
bool match(const string& s) {
    if (tokens[pos] == s) {
        pos++;
        return true;
    }
    return false;
}

// Declared here because a parenthesized factor can contain an expression.
string expression();

// Parse a value, a parenthesized expression, or unary minus. Unary minus is
// represented as a separate operation in the generated code.
string factor() {
    if (match("(")) {
        string value = expression();

        if (!match(")"))
            throw string("Missing closing parenthesis");

        return value;
    }

    if (match("-")) {
        string value = factor();
        string temp = newTemp();

        addOperation("uminus", value, "-", temp);

        return temp;
    }

    if (tokens[pos] != "$" &&
        tokens[pos] != ")" &&
        tokens[pos] != "+" &&
        tokens[pos] != "-" &&
        tokens[pos] != "*" &&
        tokens[pos] != "/" &&
        tokens[pos] != "^" &&
        tokens[pos] != "=") {
        return tokens[pos++];
    }

    throw string("Invalid expression");
}

// Parse exponentiation. Recursing on the right makes ^ right-associative:
// a^b^c is interpreted as a^(b^c).
string power() {
    string left = factor();

    if (match("^")) {
        string right = power();
        string temp = newTemp();

        addOperation("^", left, right, temp);

        return temp;
    }

    return left;
}

// Parse multiplication and division, which have higher precedence than
// addition and subtraction.
string term() {
    string left = power();

    while (tokens[pos] == "*" || tokens[pos] == "/") {
        string op = tokens[pos++];
        string right = power();
        string temp = newTemp();

        addOperation(op, left, right, temp);

        left = temp;
    }

    return left;
}

// Parse addition and subtraction, the lowest-precedence operators here.
string expression() {
    string left = term();

    while (tokens[pos] == "+" || tokens[pos] == "-") {
        string op = tokens[pos++];
        string right = term();
        string temp = newTemp();

        addOperation(op, left, right, temp);

        left = temp;
    }

    return left;
}

int main() {
    string input;

    cout << "Enter an arithmetic expression: ";
    getline(cin, input);

    try {
        // Tokenize the line and, if present, separate the assignment target
        // from the expression on the right-hand side.
        tokenize(input);

        string destination;

        if (tokens.size() > 2 && tokens[1] == "=") {
            destination = tokens[0];

            if (destination.empty() ||
                !(isalpha(static_cast<unsigned char>(destination[0])) ||
                  destination[0] == '_')) {
                throw string("Invalid assignment variable");
            }

            tokens.erase(tokens.begin(), tokens.begin() + 2);
        }

        // Parse the expression, then ensure no unexpected input remains.
        string result = expression();

        if (tokens[pos] != "$")
            throw string("Unexpected token: ") + tokens[pos];

        if (!destination.empty()) {
            // Add the final assignment after the RHS operations have been made.
            quads.push_back({"=", result, "-", destination});
            triples.push_back({"=", tripleOperand(result), destination});
        }

        // Display the generated operations as conventional three-address code.
        cout << "\nTHREE ADDRESS CODE (TAC)\n";

        for (const auto& q : quads) {
            if (q.op == "=")
                cout << q.result << " = " << q.arg1 << '\n';
            else if (q.op == "uminus")
                cout << q.result << " = -" << q.arg1 << '\n';
            else
                cout << q.result << " = "
                     << q.arg1 << " " << q.op << " "
                     << q.arg2 << '\n';
        }

        // Quadruple rows show each operation's result variable explicitly.
        cout << "\nQUADRUPLES\n";
        cout << "Index\tOp\tArg1\tArg2\tResult\n";

        for (size_t i = 0; i < quads.size(); i++) {
            cout << i << '\t'
                 << quads[i].op << '\t'
                 << quads[i].arg1 << '\t'
                 << quads[i].arg2 << '\t'
                 << quads[i].result << '\n';
        }

        // Triple results are implicit: later operands refer to their row index.
        cout << "\nTRIPLES\n";
        cout << "Index\tOp\tArg1\tArg2\n";

        for (size_t i = 0; i < triples.size(); i++) {
            cout << i << '\t'
                 << triples[i].op << '\t'
                 << triples[i].arg1 << '\t'
                 << triples[i].arg2 << '\n';
        }

        // The indirect-triple pointer table currently preserves the original
        // order, so each pointer refers to the triple at the same index.
        cout << "\nINDIRECT TRIPLES\n";
        cout << "Pointer\tTriple Index\n";

        for (size_t i = 0; i < triples.size(); i++) {
            cout << i << '\t' << i << '\n';
        }
    }
    catch (const string& error) {
        cerr << "Error: " << error << '\n';
        return 1;
    }

    return 0;
}