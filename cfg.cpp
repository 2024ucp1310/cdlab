#include<bits/stdc++.h>
using namespace std;

int main() {
    int n;

    cout << "Enter number of instructions: ";
    cin >> n;
    cin.ignore();

    vector<string> code(n);

    cout << "Enter TAC instructions:\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". ";
        getline(cin, code[i]);
    }

    set<int> leaders;
    leaders.insert(0);

    for (int i = 0; i < n; i++) {
        stringstream ss(code[i]);
        string word, target;
        bool jump = false;

        while (ss >> word) {
            if (word == "goto") {
                jump = true;
                ss >> target;
                break;
            }
        }

        if (jump) {
            try {
                int t = stoi(target);

                if (t >= 1 && t <= n)
                    leaders.insert(t - 1);
            } catch (...) {
                cout << "Error: Invalid jump target in instruction "
                     << i + 1 << "\n";
                return 1;
            }

            if (i + 1 < n)
                leaders.insert(i + 1);
        }
    }

    vector<int> start(leaders.begin(), leaders.end());
    vector<vector<int>> blocks;
    map<int, int> blockOf;

    for (int i = 0; i < (int)start.size(); i++) {
        int end = (i + 1 < (int)start.size())
                      ? start[i + 1] - 1
                      : n - 1;

        vector<int> block;

        for (int j = start[i]; j <= end; j++) {
            block.push_back(j);
            blockOf[j] = i;
        }

        blocks.push_back(block);
    }

    cout << "\nLEADERS:\n";
    for (int leader : leaders)
        cout << leader + 1 << " ";
    cout << "\n";

    cout << "\nBASIC BLOCKS:\n";

    for (int i = 0; i < (int)blocks.size(); i++) {
        cout << "\nB" << i + 1 << ":\n";

        for (int instruction : blocks[i])
            cout << instruction + 1 << ". "
                 << code[instruction] << "\n";
    }

    set<pair<int, int>> edges;

    for (int i = 0; i < (int)blocks.size(); i++) {
        int last = blocks[i].back();
        stringstream ss(code[last]);
        string word, target;
        bool jump = false;
        bool conditional = false;

        ss >> word;

        if (word == "if")
            conditional = true;

        ss.clear();
        ss.str(code[last]);

        while (ss >> word) {
            if (word == "goto") {
                jump = true;
                ss >> target;
                break;
            }
        }

        if (jump) {
            try {
                int t = stoi(target);

                if (t < 1 || t > n) {
                    cout << "\nError: Jump target out of range.\n";
                    return 1;
                }

                edges.insert({i, blockOf[t - 1]});
            } catch (...) {
                cout << "\nError: Invalid jump target.\n";
                return 1;
            }
        }

        if ((!jump || conditional) && i + 1 < (int)blocks.size())
            edges.insert({i, i + 1});
    }

    cout << "\nCONTROL FLOW GRAPH:\n";

    for (auto edge : edges)
        cout << "B" << edge.first + 1
             << " -> B" << edge.second + 1 << "\n";

    cout << "\nCFG generated successfully.\n";

    return 0;
}