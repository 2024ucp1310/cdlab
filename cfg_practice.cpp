#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cout<<"Enter line of code:";
    cin>>n;
    cin.ignore();
    vector<string> code(n);

    for(int i=0;i<n;i++){
        cout<<i+1<<".";
        getline(cin,code[i]);
    }
    set<int> leaders;
    leaders.insert(0);
    for(int i=0;i<n;i++){
        stringstream ss(code[i]);
        string word,target;
        bool jump = false;

        while(ss>>word){
            if(word=="jump"){
                jump = true;
                ss>>target;
                break;
            }
        }
        if(jump){
            try{
                int t = stoi(target);
                if(t>=1 && t<=n){
                    leaders.insert(t-1);
                }
            }catch(...){
                cout<<"Error";
                return 1;
            }
            if(i+1<n) leaders.insert(i+1);
        }
    }
    vector<int> start(leaders.begin(),leaders.end());
    vector<vector<int>> blocks;
    map<int,int> blocksOf;

    for(int i=0;i<start.size();i++){
        int end = (i+1<start.size()) ? start[i+1]-1:n-1;

        vector<int> block;

        for(int j=start[i];i<=end;j++){
            blocks.push_back(block);
            blocksOf[j] = i;
        }
        blocks.push_back(block);
    }

    set<pair<int,int>> edges;

    for(int i=0;i<blocks.size();i++){
        int last = blocks[i].back();
        stringstream ss(code[last]);
        string word,target;
        bool jump=false;
        bool conditional = false;
            ss>>word;
            if(word=="if") conditional = true;
        
            ss.clear();
            ss.str(code[last]);
            while(ss>>word){
                if(word=="goto"){
                    jump = true;
                    ss>>target;
                    break;
                }
            }

            if(jump){
                try{
                    int t = stoi(target);
                    if(t<1 || t>n){
                        cout<<"Error";
                        return 1;
                    }
                    edges.insert({i,blocksOf[t-1]});
                }catch(...){
                    cout<<"error";
                    return 1;
                }
            }
            if((!jump || conditional) && (i+1<blocks.size())){
                edges.insert({i,i+1});
            }

            for(auto edge : edges){
                cout<<edge.first<<"-->"<<edge.second<<"\n";
            }
        
    }

}