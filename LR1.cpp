#include<bits/stdc++.h>
using namespace std;

struct Item {
    int rule,dot;
    char look;

    bool operator<(const Item &x) const {
    if (rule != x.rule)
        return rule < x.rule;
    if (dot != x.dot)
        return dot < x.dot;
    return look < x.look;
    
    }

    bool operator==(const Item &x) const{
        return rule==x.rule && dot==x.dot && look==x.look;
    }
};

vector<pair<char,string>> prod = {
    {'Z',"S"},
    {'S',"CC"},
    {'C',"cC"},
    {'C',"d"}
};

vector<set<Item>> states;
vector<map<char, int>> trans;
map<pair<int, char>, string> ACTION;
map<pair<int, char>, int> GOTO;

bool isNonTerminal(char c){
    return c>='A' && c<='Z';
}

set<char> firstString(const string &s) {
    set<char> ans;

    if (s.empty()) {
        ans.insert('#');
        return ans;
    }

    char c = s[0];

    if (!isNonTerminal(c)) {
        ans.insert(c);
        return ans;
    }

    for (auto &p : prod) {
        if (p.first != c)
            continue;

        if (p.second == "#") {
            ans.insert('#');
        } else {
            set<char> t = firstString(p.second);

            for (char x : t) {
                if (x != '#')
                    ans.insert(x);
            }
        }
    }

    return ans;
}

set<Item> closure(set<Item> items) {
    bool changed = true;

    while (changed) {
        changed = false;
        set<Item> add;

        for (auto it : items) {
            string rhs = prod[it.rule].second;

            if (it.dot >= rhs.size())
                continue;

            char B = rhs[it.dot];

            if (!isNonTerminal(B))
                continue;

            string beta = rhs.substr(it.dot + 1);
            beta += it.look;

            set<char> lookaheads = firstString(beta);

            for (int r = 0; r < prod.size(); r++) {
                if (prod[r].first != B)
                    continue;

                for (char a : lookaheads) {
                    if (a == '#')
                        continue;

                    Item ni = {r, 0, a};

                    if (!items.count(ni))
                        add.insert(ni);
                }
            }
        }

        for (auto it : add) {
            if (items.insert(it).second)
                changed = true;
        }
    }

    return items;
}

set<Item> goTo(set<Item> items, char X) {
    set<Item> moved;

    for (auto it : items) {
        string rhs = prod[it.rule].second;

        if (it.dot < rhs.size() && rhs[it.dot] == X) {
            moved.insert({it.rule, it.dot + 1, it.look});
        }
    }

    if (moved.empty())
        return moved;

    return closure(moved);
}

void canonicalCollection() {
    states.push_back(closure({{0, 0, '$'}}));
    trans.push_back({});

    for (int i = 0; i < states.size(); i++) {
        set<char> symbols;

        for (auto it : states[i]) {
            string rhs = prod[it.rule].second;

            if (it.dot < rhs.size())
                symbols.insert(rhs[it.dot]);
        }

        for (char X : symbols) {
            set<Item> next = goTo(states[i], X);
            int j = -1;

            for (int k = 0; k < states.size(); k++) {
                if (states[k] == next) {
                    j = k;
                    break;
                }
            }

            if (j == -1) {
                j = states.size();
                states.push_back(next);
                trans.push_back({});
            }

            trans[i][X] = j;
        }
    }
}

void buildParsingTable() {
    for (int i = 0; i < states.size(); i++) {
        for (auto it : states[i]) {
            string rhs = prod[it.rule].second;

            if (it.dot < rhs.size()) {
                char a = rhs[it.dot];

                if (!isNonTerminal(a)) {
                    int j = trans[i][a];
                    ACTION[{i, a}] = "s" + to_string(j);
                }
            } else {
                if (it.rule == 0) {
                    ACTION[{i, '$'}] = "acc";
                } else {
                    ACTION[{i, it.look}] =
                        "r" + to_string(it.rule);
                }
            }
        }

        for (auto e : trans[i]) {
            if (isNonTerminal(e.first))
                GOTO[{i, e.first}] = e.second;
        }
    }
}

void printItems() {
    cout << "\nCanonical LR(1) Item Sets\n";

    for (int i = 0; i < states.size(); i++) {
        cout << "\nI" << i << ":\n";

        for (auto it : states[i]) {
            cout << prod[it.rule].first << " -> ";

            string rhs = prod[it.rule].second;

            for (int j = 0; j <= rhs.size(); j++) {
                if (j == it.dot)
                    cout << ".";

                if (j < rhs.size())
                    cout << rhs[j];
            }

            cout << ", " << it.look << "\n";
        }
    }
}

void printTables() {
    cout << "\nACTION Table\n";
    cout << "State\tc\td\t$\n";

    for (int i = 0; i < states.size(); i++) {
        cout << i << "\t";

        for (char c : string("cd$")) {
            if (ACTION.count({i, c}))
                cout << ACTION[{i, c}];
            else
                cout << "-";

            cout << "\t";
        }

        cout << "\n";
    }

    cout << "\nGOTO Table\n";
    cout << "State\tS\tC\n";

    for (int i = 0; i < states.size(); i++) {
        cout << i << "\t";

        for (char c : string("SC")) {
            if (GOTO.count({i, c}))
                cout << GOTO[{i, c}];
            else
                cout << "-";

            cout << "\t";
        }

        cout << "\n";
    }
}

void parseInput(string input) {
    input += '$';

    vector<int> st = {0};
    vector<char> symbols;

    int pos = 0;

    cout << "\nParsing Steps\n";
    cout << "Stack\t\tInput\t\tAction\n";

    while (true) {
        int state = st.back();
        char a = input[pos];

        for (int x : st)
            cout << x << " ";

        cout << "\t\t" << input.substr(pos) << "\t\t";

        if (!ACTION.count({state, a})) {
            cout << "Reject\n";
            cout << "String Rejected\n";
            return;
        }

        string act = ACTION[{state, a}];

        if (act == "acc") {
            cout << "Accept\n";
            cout << "String Accepted\n";
            return;
        }

        if (act[0] == 's') {
            int next = stoi(act.substr(1));

            cout << "Shift " << next << "\n";

            symbols.push_back(a);
            st.push_back(next);
            pos++;
        } else {
            int r = stoi(act.substr(1));
            int len = prod[r].second.size();

            cout << "Reduce by "
                 << prod[r].first << " -> "
                 << prod[r].second << "\n";

            for (int k = 0; k < len; k++) {
                st.pop_back();
                symbols.pop_back();
            }

            char A = prod[r].first;
            int next = GOTO[{st.back(), A}];

            symbols.push_back(A);
            st.push_back(next);
        }
    }
}

int main() {
    cout << "Grammar:\n";
    cout << "1. S -> CC\n";
    cout << "2. C -> cC\n";
    cout << "3. C -> d\n";

    canonicalCollection();
    buildParsingTable();

    printItems();
    printTables();

    string input;

    cout << "\nEnter input string: ";
    cin >> input;

    parseInput(input);

    return 0;
}

