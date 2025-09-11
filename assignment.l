%option noyywrap
%{
#include<stdio.h>
#include<string.h>
int line=1;
FILE *in;
FILE *out;
%}
let         [a-zA-Z_]
digit       [0-9]
digits      {digit}+
id          {let}({let}|{digit})*
keyword     "if"|"else"|"switch"|"case"|"while"|"for"|"int"|"float"|"double"|"break"|"default"|"void"
bit         "<<"|">>"|"\\^"|&|"\\|"
ass         "="|"<<="|">>="|"&="|"\\^="|"\\|="
number      [+-]?{digits}(\.{digits})?(e[+-]?{digits})?
parthe      [()]
curly       [{}]
seprator    [,;:]
func        {id}[ \t]*\(".*"\)
singlecmms  "//"[^\n]*
multicmms   "/\\*"([^*]|\*+[^*/])*\*+"/"
literals    \"([^\\\"\n]|\\.)*\"
%%
\n              {line++;}
{singlecmms}    {line++;}
{multicmms}     {
                    for(int i=0;yytext[i];i++)
                        if (yytext[i]=='\n') line++;
                }
{keyword}       { fprintf(out, "<KEYWORD, %s\t: %d>\n", yytext, line); }
{func}          { fprintf(out, "<FUNCTION, %s\t: %d>\n", yytext, line); }
{id}            { fprintf(out, "<IDENTIFIER, %s\t: %d>\n", yytext, line); }
{number}        { fprintf(out, "<NUMBER, %s\t: %d>\n", yytext, line); }
{ass}           { fprintf(out, "<ASSIGNMENT_OP, %s\t: %d>\n", yytext, line); }
{bit}           { fprintf(out, "<BITWISE_OP, %s\t: %d>\n", yytext, line); }
{parthe}        { fprintf(out, "<PARENTHESIS, %s\t: %d>\n", yytext, line); }
{curly}         { fprintf(out, "<CURLY_BRACE, %s\t: %d>\n", yytext, line); }
{seprator}      { fprintf(out, "<SEPARATOR, %s\t: %d>\n", yytext, line); }
{literals}       { fprintf(out, "<STRING_LITERAL, %s\t: %d>\n", yytext, line); }
%%
int main()
{
    in=fopen("input.txt","r");
    out=fopen("output.txt","w");
    yyin=in;
    yylex();
    fclose(in);
    fclose(out);
    return 0;
}
