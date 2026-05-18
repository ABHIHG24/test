%{
    #include "y.tab.h"
%}

%%
"for"                  { return FOR; }
[a-zA-Z_][a-zA-Z0-9_]* { return ID; }
[0-9]+                 { return NUM; }
[ \t\n]                { ; } 
.                      { return yytext[0]; }
%%

int yywrap() { 
    return 1; 
}

%{
    #include <stdio.h>
    #include <stdlib.h>
    int yylex();
    int yyerror(char *s);
    int count = 0; /* Tracks nesting depth */
%}

%token FOR ID NUM

%%
S : FOR_STMT { 
        if(count >= 3) {
            printf("Valid! Nested FOR loop (>= 3 levels) accepted.\nNesting Level: %d\n", count);
        } else {
            printf("Valid syntax, but nesting level is only %d. (Minimum 3 required).\n", count);
        }
        return 0; 
    }
  ;

/* The FOR loop structure */
FOR_STMT : FOR '(' COND ';' COND ';' COND ')' '{' BODY '}' { count++; }
         ;

/* The body can contain another FOR loop, or be empty */
BODY : FOR_STMT
     | /* empty */
     ;

/* Dummy rules to accept basic code like i=0, i<5, i++ inside the brackets */
COND : ID '=' NUM 
     | ID '<' NUM 
     | ID '+' '+' 
     | ID '=' ID 
     | ID '<' ID 
     | /* empty */ 
     ;
%%

int main() {
    printf("Enter nested FOR loops:\n");
    yyparse();
    return 0;
}

int yyerror(char *s) {
    printf("Invalid Syntax\n");
    return 1;
}
for(i=0; i<5; i++) { for(j=0; j<5; j++) { for(k=0; k<5; k++) { } } }


//prg 2 
%{
    #include "y.tab.h"
%}

%%
"int"|"float"|"char"|"void" { return TYPE; }
[a-zA-Z_][a-zA-Z0-9_]* { return ID; }
[ \t\n]                     { ; }
.                           { return yytext[0]; }
%%

int yywrap() { 
    return 1; 
}

%{
    #include <stdio.h>
    int yylex();
    int yyerror(char *s);
%}

%token TYPE ID

%%
S : TYPE ID '(' PARAM ')' '{' BODY '}' { printf("Valid Function Definition\n"); return 0; }
  ;

/* Allows parameters like "int a, int b" or nothing */
PARAM : TYPE ID ',' PARAM 
      | TYPE ID 
      | /* empty */ 
      ;

/* Allows basic statements inside the curly braces or nothing */
BODY  : TYPE ID ';' BODY 
      | ID '=' ID ';' BODY 
      | /* empty */ 
      ;
%%

int main() {
    printf("Enter a C function:\n");
    yyparse();
    return 0;
}

int yyerror(char *s) {
    printf("Invalid Function Definition\n");
    return 1;
}
void calculation(int x) { int y; }