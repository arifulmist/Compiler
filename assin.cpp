#include <bits/stdc++.h>
using namespace std;

ofstream fileout("output.txt", ios_base::out);

bool idOrKey(char ch)
{
    return isalnum(ch) || ch == '_';
}

bool digit(string a)
{
    int cnt = 0, n = a.size();
    if (a.empty())
        return false;
    if (a[0] != '-' && !isdigit(a[0]) && a[0] != '.')
        return false;
    if (a[0] == '.')
        cnt++;
    for (int i = 1; i < n; i++)
    {
        if (!isdigit(a[i]) && a[i] != '.')
            return false;
        if (a[i] == '.')
            cnt++;
    }
    return cnt <= 1;
}

bool id(string s)
{
    if (s.empty() || isdigit(s[0]))
        return false;
    for (char ch : s)
    {
        if (!idOrKey(ch))
            return false;
    }
    return true;
}

bool op(string ch)
{
    vector<string> ops = {"+", "-", "*", "%", "&&", "||", "&", "|", "<<", ">>","^",
                          "=", "+=", "/","/=", "//","%=", "!", "!=", "-=", "==", ">", "<"};
    return find(ops.begin(), ops.end(), ch) != ops.end();
}

bool space(char ch)
{
    return ch == ' ' || ch == '\n' || ch == '\t';
}

bool keyword(string a)
{
    vector<string> keys = {"if", "else", "else if", "for", "while", "do", "break", "int",
                           "char", "float", "double", "unsigned", "const", "return", "include","void"};
    return find(keys.begin(), keys.end(), a) != keys.end();
}

bool interrupt(char ch)
{
    vector<char> br = {'(', ')', '{', '}', '[', ']', ',', '.', ';', '?', ':'};
    return find(br.begin(), br.end(), ch) != br.end();
}

class SymbolInfo
{
    string symbol, symbolType;

public:
    SymbolInfo(string symbol, string symbolType) : symbol(symbol), symbolType(symbolType) {}
    string getSymbol() { return symbol; }
    string getSymbolType() { return symbolType; }
};

class SymbolTable
{
    vector<SymbolInfo> table[12];

public:
    void insertVal(string symbol, string symbolType)
    {
        if (!lookup(symbol))
        {
            SymbolInfo obj(symbol, symbolType);
            int hashVal = hashFunc(symbol);
            table[hashVal].push_back(obj);
            fileout << "Inserted at position " << hashVal << "," << (int)table[hashVal].size() - 1 << endl;
            print();
        }
        else
        {
            fileout << "Value already exists" << endl;
        }
    }

    bool lookup(string symbol)
    {
        int hashVal = hashFunc(symbol);
        for (int j = 0; j < table[hashVal].size(); j++)
        {
            if (table[hashVal][j].getSymbol() == symbol)
            {
                fileout << "Found at " << hashVal << "," << j << endl;
                return true;
            }
        }
        return false;
    }

    void print()
    {
        for (int i = 0; i < 12; i++)
        {
            fileout << i << " -> ";
            for (auto &e : table[i])
            {
                fileout << "<" << e.getSymbol() << "," << e.getSymbolType() << "> ";
            }
            fileout << endl;
        }
    }

    int hashFunc(string symbol)
    {
        int sum = 0;
        if (symbol.length() >= 1)
            sum += symbol[0];
        if (symbol.length() >= 2)
            sum += symbol[1];
        if (symbol.length() >= 3)
            sum += symbol[2];
        return (sum * 2) % 12;
    }
};

int main()
{
    SymbolTable ob;
    ifstream input("sample_input2.txt");

    ofstream key("output1_keyword.txt");
    ofstream func("output1_function.txt");
    ofstream identifier("output1_id.txt");
    ofstream operat("output1_oper.txt");
    ofstream num("output1_number.txt");
    ofstream liter("output1_literal.txt");

    string s;
    int line = 1;
    while (getline(input, s))
    {
        
        int n = s.size();
        string token = "", lit = "", temp = "";
        bool literal = false;

        for (int i = 0; i <= n; i++)
        {
           
            if (s[i] == '/' && i + 1 < n && s[i + 1] == '/')
            {
                break; // it's a comment, skip to next line
            }
            char ch = s[i];
            if (ch == '"')
            {
                literal = !literal;
                lit += ch;
                if (!literal)
                {
                    liter << lit << " " << line << endl;
                    ob.insertVal(lit, "Literal");
                    lit = "";
                }
                continue;
            }

            if (literal)
            {
                lit += ch;
                continue;
            }

            if (idOrKey(ch))
            {
                token += ch;
                continue;
            }

            // Process token
            if (!token.empty())
            {
                if (keyword(token))
                {
                    key << token << " " << line << endl;
                    ob.insertVal(token, "Keyword");
                }
                else if (id(token))
                {
                    if (ch == '(')
                    {
                        func << token << " " << line << endl;
                        ob.insertVal(token, "Function");
                    }
                    else
                    {
                        identifier << token << " " << line << endl;
                        ob.insertVal(token, "Identifier");
                    }
                }
                else if (digit(token))
                {
                    num << token << " " << line << endl;
                    ob.insertVal(token, "Number");
                }
                else
                {
                    cout << "Lexical error at line " << line << ": " << token << endl;
                }
                token = "";
            }

            // Check for 2-character operators
            string op1(1, ch);
            if (i + 1 < n)
            {
                string op2 = op1 + s[i + 1];
                if (op(op2))
                {
                    operat << op2 << " " << line << endl;
                    ob.insertVal(op2, "Operator");
                    i++;
                    continue;
                }
            }

            if (op(op1))
            {
                operat << op1 << " " << line << endl;
                ob.insertVal(op1, "Operator");
            }
            else if (!space(ch) && !interrupt(ch))
            {
                cout << "Lexical error at line " << line << ": " << ch << endl;
            }
        }

        line++;
    }

    input.close();
    return 0;
}
