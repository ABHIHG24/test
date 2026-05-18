%{
    #include "y.tab.h"
%}

%%
[a-z0-9] { yylval.c = yytext[0]; return ID; }
"\n"     { return '\n'; }
.        { return yytext[0]; }
%%

int yywrap() { return 1; }


%{
    #include <stdio.h>
    int yylex();
    int yyerror(char*s);

    /* INDEPENDENT ARRAYS: No structs! */
    char op[20], a1[20], a2[20], res[20];
    int i = 0;
    char t = 'A'; /* Temp variables will just be A, B, C... */

    /* Tiny helper function to keep your Yacc rules short */
    char add(char x, char y, char o) {
        op[i] = o;
        a1[i] = x;
        a2[i] = y;
        res[i] = t;
        i++;
        return t++; /* Returns the current temp var, then moves to next letter */
    }
%}

%union { char c; }
%token <c> ID
%type <c> E
%left '+' '-'
%left '*' '/'

%%

/* Look how clean these rules are now! */
S : ID '=' E '\n' { 
        /* Save the final assignment (e.g., x = B) */
        op[i] = '='; a1[i] = $3; a2[i] = '-'; res[i] = $1; i++; 
        return 0; 
    }
  ;

E : E '+' E { $$ = add($1, $3, '+'); }
  | E '-' E { $$ = add($1, $3, '-'); }
  | E '*' E { $$ = add($1, $3, '*'); }
  | E '/' E { $$ = add($1, $3, '/'); }
  | '(' E ')' { $$ = $2; }
  | ID      { $$ = $1; }
  ;

%%

int main() {
    printf("Enter code (e.g. x=a+b*c):\n");
    yyparse();

    /* ALL PRINTING HAPPENS DOWN HERE */
    printf("\n--- TAC ---\n");
    for(int j=0; j<i; j++) {
        if(op[j] == '=') printf("%c = %c\n", res[j], a1[j]);
        else printf("%c = %c %c %c\n", res[j], a1[j], op[j], a2[j]);
    }
    
    printf("\n--- Quadruples ---\n");
    for(int j=0; j<i; j++) 
        printf("%c\t%c\t%c\t%c\n", op[j], a1[j], a2[j], res[j]);
    
    printf("\n--- Triples ---\n");
    for(int j=0; j<i; j++) 
        printf("%d\t%c\t%c\t%c\n", j, op[j], a1[j], a2[j]);

    return 0;
}

int yyerror(char*s) { 
    return 1; 
}

x=a+b*c