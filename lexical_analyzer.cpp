#include<bits/stdc++.h>

using namespace std;

bool iskeyword(string s){
    set<string> st = {"if","else","while","do","for","int","double","float","break","continue",
    "long","const","bool","return"};

    return st.count(s);
}
bool isoperator(char ch){
    set<char> st = {'+','-','/','*','>','<','&','|','!','='};
    return st.count(ch);
}
bool isdelimeter(char ch){
    set<char> st = {',',';','(',')','{','}','[',']'};
    return st.count(ch);
}

int main(){

    ifstream file("input.txt");
    if(!file){
        cout<<"Error opening file.";
        return 0;
    }
    vector<string> symbolTable;
    vector<string> errors;

    int line_no = 0;
    string line;
    while(getline(file,line)){
        int i = 0;
        line_no++;
        while(i<line.length()){
            
            char ch = line[i];

            if(isspace(ch)){
                i++;
                continue;
            }

            // keyword or identifier
            if(isalpha(ch) || ch=='_'){
                string word = "";
                while(i<line.length() && (isalnum(line[i]) || line[i]=='_')){
                    word += line[i];
                    i++;
                }
                if(iskeyword(word)){
                    cout<<"Keyword :"<<word<<endl;
                }
                else{
                    cout<<"Identifier :"<<word<<endl;
                    bool alreadyexists = false;
                    for(auto &x : symbolTable){
                        if(x==word){
                            alreadyexists = true;
                            break;
                        }
                    }
                    if(!alreadyexists) symbolTable.push_back(word);
                }
                continue;
            }

            // constants
            if(isdigit(ch)){
                string digit = "";
                bool decimal = false;
                while(i<line.length() && (isdigit(line[i]) || ch=='.')){
                    if(line[i]=='.'){
                        if(decimal) break;
                        decimal = true;
                    }
                    digit += line[i];
                    i++;
                }

                if (i < line.length() &&
                    (isalpha(line[i]) || line[i] == '_')) {

                    string invalid = digit;

                    while (i < line.length() &&
                           (isalnum(line[i]) || line[i] == '_')) {

                        invalid += line[i];
                        i++;
                    }

                    errors.push_back(
                        "Line " + to_string(line_no) +
                        ": Invalid identifier '" + invalid + "'"
                    );

                    cout << "Invalid Token  : " << invalid << endl;

                    continue;
                }

                // Check for multiple decimal points
                if (i < line.length() && line[i] == '.') {

                    string invalid = digit;
                    invalid += line[i];
                    i++;

                    while (i < line.length() &&
                           (isdigit(line[i]) || isalpha(line[i]))) {

                        invalid += line[i];
                        i++;
                    }

                    errors.push_back(
                        "Line " + to_string(line_no) +
                        ": Invalid constant '" + invalid + "'"
                    );

                    cout << "Invalid Token  : " << invalid << endl;

                    continue;
                }


                cout<<"Constant :"<<digit<<endl;
                continue;
            }

            // char constant 
            if(ch == '\''){
                string constant = "";
                constant += ch;
                i++;

                if(i<line.length()){
                    constant += line[i];
                    i++;
                }
                if(i<line.length() && line[i]=='\''){
                    constant += line[i];
                    i++;
                    cout<<"Char Constant :"<<constant<<endl;
                }else{
                    errors.push_back("Line"+to_string(line_no)+": Invalid char constant. ");
                }
                continue;
            }

            //string constant
            if(ch=='"'){
                string str = "";
                str += ch;
                i++;

                while(i<line.length() && line[i]!='"'){
                    str += line[i];
                    i++;
                }
                if(i<line.length() && line[i]=='"'){
                    str += line[i];
                    i++;
                    cout<<"String Constant:"<<str<<endl;
                }
                else{
                    errors.push_back("Line no :"+to_string(line_no)+": No closing of string.");
                }
                continue;
            }

            if(isoperator(ch)){
                string op = "";
                op += ch;

                if(i+1<line.length()){
                    string two = line.substr(i,2);

                    if(two==">="||two=="<="||two=="=="||two=="!="){
                        op = two;
                        i+=2;

                        cout<<"Operator :"<<op<<endl;
                        continue;
                    }
                }
                i++;
                cout<<"Operator :"<<op<<endl;
                continue;
            }

            // delimeters
            if(isdelimeter(ch)){
                cout<<"Delimeter :"<<ch<<endl;
                i++;
                continue;
            }

            errors.push_back("Line"+to_string(line_no)+": Invalid symbol");
            i++;
        }
    }

    file.close();

    cout<<"SYMBOL TABLE"<<endl;
    cout<<"Sr. No\t"<<"Identifier\n";
    for(int i=0;i<symbolTable.size();i++){
        cout<<i+1<<"\t"<<symbolTable[i]<<"\n";
    }
    for(auto &x : errors){
        cout<<x<<"\n";
    }
    return 0;
}

