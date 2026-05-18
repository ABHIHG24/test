%{
#include <stdio.h>
int c = 0, w = 0, s = 0 , l = 0;
%}

%%
[a-zA-Z0-9]+ { w++; c += yyleng; }
[ \t]        { s++; c++; }          /* Added c++ here */
[\n]         { l++; c++; }          /* Added c++ here */
.            { c++; }
%%

int main(){
    printf("enter the string (Ctrl+D to stop)\n");
    yylex();
    printf("chars %d , words %d , space %d , lines %d\n" , c , w , s , l);
    return 0;
}

int yywrap(){
    return 1;
}


//prg2
%{
#include "y.tab.h"
%}

%%
"a"     { return 'a'; }
"b"     { return 'b'; }
"c"     { return 'c'; }
"\n"    { return '\n'; }
.       { return yytext[0]; } /* Catch-all for invalid characters */
%%

int yywrap() {
    return 1;
}


%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
int yyerror(char* s);
%}

%%
/* The main rule: Part A followed by Part B and an Enter key */
S : A B '\n'  { printf("Valid String\n"); exit(0); } 
  ;

/* Part A matches equal numbers of a's and b's (a^n b^n) */
A : 'a' A 'b' 
  | /* empty */ 
  ;

/* Part B matches equal numbers of b's and c's (b^m c^m) */
B : 'b' B 'c' 
  | /* empty */ 
  ;
%%

int main() {
    printf("Enter the string:\n");
    yyparse();
    return 0;
}

int yyerror(char* s) {
    printf("Invalid String\n");
    return 0;
}

abbc 
abbbc