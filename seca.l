%option noyywrap
%{
	#include<stdio.h>
	 FILE *yyin, *yyout;
	int co = 0;
%}

ord "ORD"[0-9A-F]{6}
cn ([A-Z][a-zA-Z]*[ \t]*)+
ea [a-z]+[a-z0-9\\._]*@("yahoo"|"gmail")\.("com"|"org")
doo [0-3][0-9]\/[0-1][0-9]\/[0-9]{4}
 
%%
 
{ord}  {
          fprintf(yyout,"order: %s\n",yytext);
           co++;
 }   
{ea}   {
             fprintf(yyout,"Email: %s\n",yytext);
 }
{cn}   {
         fprintf(yyout,"ordername: %s\n",yytext);
 }
 
 
{doo}   {
               fprintf(yyout,"OrderDate: %s\n\n",yytext);
 }
[,*\\\n\t]   {}
 
%%
int main(){
  yyin = fopen("inp.txt","r");
  yyout = fopen("outpu.txt","w");
  yylex();
  fprintf(yyout,"totalorder : %d\n",co);
  fclose(yyin);
  fclose(yyout);
}