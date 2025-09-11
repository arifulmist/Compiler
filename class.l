%option noyywrap
%{
#include<stdio.h>
#include<string.h>
int line = 1;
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
literals 	\"([^\\\"\n]|\\.)*\" 
multicmms   "/*"([^*]|\*+[^*/])*\**"*/"
newline      \n
%%
{singlecmms} {line++;}
{multicmms}  {for(int i=0;yytext[i];i++)
                  if(i=='\n') line++;
			  }
{keyword}    {fprintf(out,"<KEYWORDS,%s\t:%d>\n",yytext,line);}
{id}         {fprintf(out,"<IdENTIFIER,%s\t:%d>\n",yytext,line);}	
{number}      {fprintf(out,"<NUmber,%s\t:%d>\n",yytext,line);}
{ass}         {fprintf(out,"<Assignment OPR,%s\t:%d>\n",yytext,line);}
{bit}         {fprintf(out,"<Bitwise OPR.,%s\t:%d>\n",yytext,line);}
{parthe}      {fprintf(out,"<PARENTHESES,%s\t:%d>\n",yytext,line);}
{curly}        {fprintf(out,"<CURLY .,%s\t:%d>\n",yytext,line);}
{seprator}      {fprintf(out,"<Seperator ,%s\t:%d>\n",yytext,line);}
{func}          {fprintf(out,"<Function,%s\t:%d>\n",yytext,line);}
{newline}           {line++;}
{literals} { fprintf(out, "<LITERAL,%s\t:%d>\n", yytext, line); }

%%
int main()
{
    in = fopen("input.txt", "r");
    out = fopen("output.txt", "w");
    yyin = in;
    yylex();
    fclose(in);
    fclose(out);
    return 0;
}
