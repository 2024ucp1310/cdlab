#include <iostream>
#include <map>
#include <vector>
#include <set>

using namespace std;

map<string, vector<vector<string>>> grammar;
map<string, set<string>> FIRST, FOLLOW;
set<string> nonTerminal;

// Find FIRST
set<string> first(string symbol)
{
    // Terminal
    if (nonTerminal.find(symbol) == nonTerminal.end())
        return {symbol};

    // Already calculated
    if (!FIRST[symbol].empty())
        return FIRST[symbol];

    for (auto rhs : grammar[symbol])
    {
        bool epsilon = true;

        for (string x : rhs)
        {
            set<string> temp = first(x);

            for (string s : temp)
            {
                if (s != "#")
                    FIRST[symbol].insert(s);
            }

            if (temp.find("#") == temp.end())
            {
                epsilon = false;
                break;
            }
        }

        if (epsilon)
            FIRST[symbol].insert("#");
    }

    return FIRST[symbol];
}

// Find FOLLOW
void findFollow()
{
    // First non-terminal is start symbol
    string start = grammar.begin()->first;

    FOLLOW[start].insert("$");

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (auto rule : grammar)
        {
            string lhs = rule.first;

            for (auto rhs : rule.second)
            {
                for (int i = 0; i < rhs.size(); i++)
                {
                    string current = rhs[i];

                    // Only non-terminals
                    if (nonTerminal.find(current) == nonTerminal.end())
                        continue;

                    bool addFollowLHS = true;

                    // Symbols after current symbol
                    for (int j = i + 1; j < rhs.size(); j++)
                    {
                        string next = rhs[j];

                        set<string> temp = first(next);

                        int oldSize = FOLLOW[current].size();

                        for (string s : temp)
                        {
                            if (s != "#")
                                FOLLOW[current].insert(s);
                        }

                        if (FOLLOW[current].size() > oldSize)
                            changed = true;

                        if (temp.find("#") == temp.end())
                        {
                            addFollowLHS = false;
                            break;
                        }
                    }

                    // Current is last OR remaining symbols give epsilon
                    if (addFollowLHS)
                    {
                        int oldSize = FOLLOW[current].size();

                        for (string s : FOLLOW[lhs])
                            FOLLOW[current].insert(s);

                        if (FOLLOW[current].size() > oldSize)
                            changed = true;
                    }
                }
            }
        }
    }
}

int main()
{
    int n;

    cout << "Enter number of productions: ";
    cin >> n;

    cout << "\nEnter productions as: LHS RHS1 RHS2 ...\n";
    cout << "Use # for epsilon.\n\n";

    // Input grammar
    for (int i = 0; i < n; i++)
    {
        string lhs;
        int symbols;

        cin >> lhs;
        cin >> symbols;

        nonTerminal.insert(lhs);

        vector<string> rhs;

        for (int j = 0; j < symbols; j++)
        {
            string x;
            cin >> x;
            rhs.push_back(x);
        }

        grammar[lhs].push_back(rhs);
    }

    // FIRST
    for (string nt : nonTerminal)
        first(nt);

    // FOLLOW
    findFollow();

    // Display FIRST
    cout << "\nFIRST SETS\n";

    for (string nt : nonTerminal)
    {
        cout << "FIRST(" << nt << ") = { ";

        for (string x : FIRST[nt])
            cout << x << " ";

        cout << "}\n";
    }

    // Display FOLLOW
    cout << "\nFOLLOW SETS\n";

    for (string nt : nonTerminal)
    {
        cout << "FOLLOW(" << nt << ") = { ";

        for (string x : FOLLOW[nt])
            cout << x << " ";

        cout << "}\n";
    }

    return 0;
}
