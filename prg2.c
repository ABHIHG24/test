%{
    #include <stdio.h>
    int p = 0 , n = 0 ,fp = 0 , fn = 0;
%}

%%
"-"[0-9]+[./][0-9]+ { fn++; }
[0-9]+[./][0-9]+    { fp++; }
"-"[0-9]+           { n++; }
[0-9]+              { p++; }
[ \t\n]             { ; }
.                   { ; }
%%

int main(){
    printf("enter the numbers (Ctrl+D to stop)\n");
    yylex();
    printf("Positive Int: %d\nNegative Int: %d\nPositive Frac: %d\nNegative Frac: %d\n", p, n, fp, fn);
    return 0;
}

int yywrap(){
    return 1;
}


//prg2

%{
    #include "y.tab.h"
    extern int yylval;
%}

%%
[0-9]+  { yylval = atoi(yytext); return NUM; }
[ \t]   { ; }
[\n]    { return 0; }
.       { return yytext[0]; }
%%

int yywrap(){
    return 1;
}

%{
    #include <stdio.h>
    int yylex();
    int yyerror(char* s);
%}

%token NUM
%left '+' '-'
%left '*' '/'

%%
S : E       { printf("The answer is %d\n", $1); return 0; }
  ;

E : E '+' E { $$ = $1 + $3; }
  | E '-' E { $$ = $1 - $3; }
  | E '*' E { $$ = $1 * $3; }
  | E '/' E { 
        if($3 == 0) { 
            printf("Divide by zero error!\n"); 
            return 0; 
        } 
        $$ = $1 / $3; 
    }
  | '(' E ')' { $$ = $2; }
  | NUM       { $$ = $1; }
  ;
%%

int main(){
    printf("Enter the expression:\n");
    yyparse();
    return 0;
}

int yyerror(char* s){
    printf("Invalid Expression\n");
    return 1;
}

5+2*10
10/0