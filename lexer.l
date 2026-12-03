%{
    #include<bits/stdc++.h>
    using namespace std;

    ofstream symbolTable;

    set<string> keywords = {
        "int", "float", "double", "char", "if",
    "else", "for", "while", "return",
    "void", "class", "public", "private"
    };

    void addsymbol(string name,string type){
        symbolTable << name << " "<<type<<endl;
    }
%}

%%
    [ \t\n]+  {cout<<"";}
    [0-9]+\.[0-9]+ {cout<<"CONSTANT"<<yytext;}

%%

int main()
{
    symbolTable.open("symbol_table.txt");

    cout << "===== LEXICAL ANALYZER =====" << endl;
    cout << endl;

    yylex();

    symbolTable.close();

    cout << endl;
    cout << "===== SYMBOL TABLE =====" << endl;

    ifstream file("symbol_table.txt");
    string line;

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();

    return 0;
}
int yywrap()
{
    return 1;
}