%option noyywrap
%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "phone.tab.h"
%}
WS [ \t]+
DIGIT [0-9]
NUMBER [-]?{DIGIT}+(\.{DIGIT}+)?
keyword [a-zA-z]+
comma [,]
%%
{NUMBER} { sscanf(yytext,"%lf", &yylval);
return NUMBER; }
"+" { return PLUS; }
"-" { return MINUS; }
"/" { return SLASH; }
"*" { return ASTERISK; }
"(" { return LPAREN; }
")" { return RPAREN; }
"\n" { return NEWLINE; }
"sum" {return  SUM;}
{WS} { /* No action and no return */}
{keyword} {return keyword;}
{comma} {return comma;}
%%