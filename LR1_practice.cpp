#include<bits/stdc++.h>
using namespace std;

struct Item{
    int rule,dot;
    char look;

    bool operator<(const Item& x) const{
        if(rule != x.rule) return rule < x.rule;
        if(dot!=x.dot) return dot<x.dot;
        return look<x.look;
    }

    bool operator==(const Item& x) const{
        return rule==x.rulw && dot==x.dot && look==x.look;
    }
};

vector<pair<char,string>> prod = {
    {'Z',"S"},
    {'S',"CC"},
    {'C',"cC"},
    {'C',"d"}
};

vector<set<Item>> states;
vector<map<char,int>> trans;
map<pair<int,char>,string> ACTION;
map<pair<int,char>,int> GOTO;

bool isNonTerminal(char c){
    return c>='A' && c<='Z';
}

set<char> firststring(const string& s){
    set<char> ans;
    if(s.empty()){
        ans.insert("#");
        return ans;
    }
    if(!isNonTerminal(s[0])){
        ans.insert(s[0]);
        return ans;
    }
    char c = s[0];

    for(auto &it : prod){
        if(p.first!=c) continue;

        if(p.second=="#"){
            ans.insert('#');
        }else{
            set<char> t = firststring(p.second);

            for(char x : t){
                if(x!='#') ans.insert(x);
            }
        }
    }
    return ans;
}

set<Item> closure(set<Item> items){
    bool changed = true;

    while(changed){
        changed = false;
        set<Item> add;
        for(auto it : items){
            string rhs = prod[it.rule].second;

            if(it.dot>=rhs.size()) continue;

            char B = rhs[it.dot];

            if(!isNonTerminal(B)) continue;

            string beta = rhs.substr(it.dot+1);
            beta += it.look;

            set<char> lookaheads = firststring(beta);

            for(int r=0;r<prod.size();r++){
                if(prod[r].first!=B) continue;

                for(char a : lookaheads){
                    if(a=='#') continue;
                }
            }
        }
    }
}
