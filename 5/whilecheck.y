%{
#include <stdio.h>
#include <stdlib.h>

int yylex();
void yyerror(const char *s);
%}

%token WHILE ID LT GT EQ ASSIGN PLUS MINUS MUL DIV LPAREN RPAREN SEMI

%%

stmt:
      WHILE LPAREN cond RPAREN assign_stmt   { printf("Valid while statement syntax.\n"); return 0; }
    ;

cond:
      ID relop ID
    ;

relop:
      LT | GT | EQ
    ;

assign_stmt:
      ID ASSIGN expr SEMI
    ;

expr:
      ID
    | ID PLUS ID
    | ID MINUS ID
    | ID MUL ID
    | ID DIV ID
    ;

%%

void yyerror(const char *s) {
    printf("Invalid while statement.\n");
}

int main() {
    printf("Enter a while statement:\n");
    yyparse();
    return 0;
}
