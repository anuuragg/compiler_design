%{
#include <stdio.h>
#include <string.h>

int lineNumber = 1;
%}

%%

"the"|"a"|"an"|"this"|"that"|"these"|"those"                        { printf("Article: %s\n", yytext); }

"is"|"am"|"are"|"was"|"were"|"be"|"being"|"been"                    { printf("Verb (to be): %s\n", yytext); }

"have"|"has"|"had"|"do"|"does"|"did"|"go"|"goes"|"went"             { printf("Verb: %s\n", yytext); }

"and"|"or"|"but"|"because"|"so"|"although"|"if"|"then"              { printf("Conjunction: %s\n", yytext); }

"in"|"on"|"at"|"by"|"for"|"with"|"about"|"under"|"over"|"to"        { printf("Preposition: %s\n", yytext); }

"he"|"she"|"it"|"they"|"we"|"you"|"I"                               { printf("Pronoun: %s\n", yytext); }

[0-9]+                                                               { printf("Number: %s\n", yytext); }

[A-Z][a-z]*                                                          { printf("Proper Noun: %s\n", yytext); }

[a-z]+                                                               { printf("Word: %s\n", yytext); }

[.,!?;:]                                                             { printf("Punctuation: %s\n", yytext); }

\"[^\"]*\"                                                           { printf("Quoted Text: %s\n", yytext); }

\n                                                                   { lineNumber++; }

[ \t\r]+                                                             { /* Ignore spaces/tabs */ }

.                                                                    { printf("Unknown Symbol: %s\n", yytext); }

%%

int main(int argc, char *argv[]) {
    if (argc > 1) {
        FILE *file = fopen(argv[1], "r");
        if (!file) {
            printf("Error opening file %s\n", argv[1]);
            return 1;
        }
        yyin = file;
    }
    yylex();
    printf("\nTotal Lines: %d\n", lineNumber);
    return 0;
}

int yywrap() { return 1; }
