%{
    #include <stdio.h>
%}

%%

[a-z]"="[0-9]+             { 
                               /* Matches lines like a=45 */
                               printf("MOV R0, %s\n", yytext+2); 
                               printf("MOV %c, R0\n\n", yytext[0]); 
                           }

[a-z]"="[a-z][-+*/][a-z]   { 
                               /* Matches ANY math like c=a+b, a=a-b */
                               printf("MOV R0, %c\n", yytext[2]); 
                               
                               if(yytext[3] == '+') printf("ADD R0, %c\n", yytext[4]);
                               if(yytext[3] == '-') printf("SUB R0, %c\n", yytext[4]);
                               if(yytext[3] == '*') printf("MUL R0, %c\n", yytext[4]);
                               if(yytext[3] == '/') printf("DIV R0, %c\n", yytext[4]);
                               
                               printf("MOV %c, R0\n\n", yytext[0]); 
                           }

"printf(".*")"             {
                               /* Matches any printf statement */
                               printf("CALL printf\n\n");
                           }
"$"                           {return 0;}
.|\n                       { ; }  /* MAGIC RULE: Ignores everything else */


%%

int main() {
    printf("Enter C code :\n");
    yylex();
    return 0;
}

int yywrap() {
    return 1;
}

int a,b,c;
a=0;
b=9;
c=a+b;