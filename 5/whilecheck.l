%{
#include "y.tab.h"
%}

%%

"while"             { return WHILE; }
[a-zA-Z][a-zA-Z0-9]* { return ID; }
"<"                 { return LT; }
">"                 { return GT; }
"=="                { return EQ; }
"="                 { return ASSIGN; }
"+"                 { return PLUS; }
"-"                 { return MINUS; }
"*"                 { return MUL; }
"/"                 { return DIV; }
"("                 { return LPAREN; }
")"                 { return RPAREN; }
";"                 { return SEMI; }
[ \t\n]             ;     /* ignore whitespace */
.                   { return yytext[0]; }

%%

int yywrap() {
    return 1;
}
