%option noyywrap
%{
#include<stdio.h>
#include<string.h>
FILE *yyin, *yyout;
int co = 0;

const char* get_operator(const char* num)
{
if(strncmp(num,"+88017",6)==0)
{ 
 return "gp"; 
}
else if(strncmp(num,"+88019",6)==0)
{
 return "Banglalink";
}
else 
{
 return "unknown";
}


}
%}
nid  [0-9]{10}
name ([A-Z][a-zA-Z\\.]*[ \t]*)+
dab ([0-3][0-9])([A-Za-z]+)([0-9]{4})
number  \+880\d{4}-\d{6}

%%

{nid}   {
	     fprintf(yyout,"NID: %s\n",yytext);
	     co++;
        }

{name} {
	fprintf(yyout,"CUSTOMER: %s\n",yytext);
	
}

{dab}  {
          fprintf(yyout,"dathe of birth: %s %s %s\n",yytext,yytext+3,yytext+7);
        }
{number}  {
         const char* operator = get_operator(yytext);
		  fprintf(yyout,"NUmber: %s operator %s\n",yytext,operator);
} 

[,*\\\n] {}
%%

int main(){
 yyin = fopen("input.txt","r");
  yyout = fopen("output.txt","w");
	yylex();
	fprintf(yyout,"Total nid member: %d\n",co);
	 fclose(yyin);
    fclose(yyout);
    return 0;
	
}