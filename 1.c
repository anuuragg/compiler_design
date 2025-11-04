#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LEXEME 512

const char *keywords[] = {
    "auto","break","case","char","const","continue","default","do","double","else",
    "enum","extern","float","for","goto","if","inline","int","long","register",
    "restrict","return","short","signed","sizeof","static","struct","switch",
    "typedef","union","unsigned","void","volatile","while", "_Bool", "_Complex", "_Imaginary", NULL
};

int isKeyword(const char *lexeme) {
    for (int i = 0; keywords[i]; ++i)
        if (strcmp(lexeme, keywords[i]) == 0)
            return 1;
    return 0;
}

void printToken(const char *type, const char *lexeme) {
    printf("%-15s : %s\n", type, lexeme);
}

int peekChar(FILE *file) {
    int ch = fgetc(file);
    if (ch == EOF) return EOF;
    ungetc(ch, file);
    return ch;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source-file.c>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (isspace(ch)) continue;

        if (ch == '#') {
            char lexeme[MAX_LEXEME];
            int i = 0;
            lexeme[i++] = '#';
            while ((ch = fgetc(file)) != EOF && ch != '\n' && i < MAX_LEXEME - 1)
                lexeme[i++] = (char)ch;
            lexeme[i] = '\0';
            printToken("PREPROCESSOR", lexeme);
            continue;
        }

        if (ch == '/') {
            int next = peekChar(file);
            if (next == '/') {
                fgetc(file);
                while ((ch = fgetc(file)) != EOF && ch != '\n');
                continue;
            } else if (next == '*') {
                fgetc(file);
                int prev = 0;
                while ((ch = fgetc(file)) != EOF) {
                    if (prev == '*' && ch == '/') break;
                    prev = ch;
                }
                continue;
            } else {
                int nextChar = fgetc(file);
                if (nextChar == '=')
                    printToken("OPERATOR", "/=");
                else {
                    if (nextChar != EOF) ungetc(nextChar, file);
                    printToken("OPERATOR", "/");
                }
                continue;
            }
        }

        if (ch == '"') {
            char lexeme[MAX_LEXEME];
            int i = 0;
            lexeme[i++] = '"';
            while ((ch = fgetc(file)) != EOF) {
                lexeme[i++] = (char)ch;
                if (ch == '"' && lexeme[i - 2] != '\\') break;
                if (i >= MAX_LEXEME - 1) break;
            }
            lexeme[i] = '\0';
            printToken("STRING_LITERAL", lexeme);
            continue;
        }

        if (ch == '\'') {
            char lexeme[MAX_LEXEME];
            int i = 0;
            lexeme[i++] = '\'';
            while ((ch = fgetc(file)) != EOF) {
                lexeme[i++] = (char)ch;
                if (ch == '\'' && lexeme[i - 2] != '\\') break;
                if (i >= MAX_LEXEME - 1) break;
            }
            lexeme[i] = '\0';
            printToken("CHAR_CONST", lexeme);
            continue;
        }

        if (isalpha(ch) || ch == '_') {
            char lexeme[MAX_LEXEME];
            int i = 0;
            lexeme[i++] = (char)ch;
            while ((ch = peekChar(file)) != EOF && (isalnum(ch) || ch == '_')) {
                lexeme[i++] = (char)fgetc(file);
                if (i >= MAX_LEXEME - 1) break;
            }
            lexeme[i] = '\0';
            if (isKeyword(lexeme)) printToken("KEYWORD", lexeme);
            else printToken("IDENTIFIER", lexeme);
            continue;
        }

        if (isdigit(ch) || (ch == '.' && isdigit(peekChar(file)))) {
            char lexeme[MAX_LEXEME];
            int i = 0;
            int hasDot = 0;
            lexeme[i++] = (char)ch;
            while ((ch = peekChar(file)) != EOF && (isdigit(ch) || ch == '.' || ch == 'e' || ch == 'E' || ch == '+' || ch == '-')) {
                if (ch == '.') {
                    if (hasDot) break;
                    hasDot = 1;
                    lexeme[i++] = (char)fgetc(file);
                } else if (ch == 'e' || ch == 'E') {
                    lexeme[i++] = (char)fgetc(file);
                    if (peekChar(file) == '+' || peekChar(file) == '-')
                        lexeme[i++] = (char)fgetc(file);
                    while (isdigit(peekChar(file)))
                        lexeme[i++] = (char)fgetc(file);
                    break;
                } else if (isdigit(ch)) {
                    lexeme[i++] = (char)fgetc(file);
                } else break;
                if (i >= MAX_LEXEME - 1) break;
            }
            lexeme[i] = '\0';
            if (strchr(lexeme, '.') || strchr(lexeme, 'e') || strchr(lexeme, 'E'))
                printToken("FLOAT_CONST", lexeme);
            else
                printToken("INT_CONST", lexeme);
            continue;
        }

        if (strchr("+-*%=!<>;&|^:,().{}[]~?", ch)) {
            char two[3] = {0, 0, 0};
            int next = peekChar(file);
            two[0] = (char)ch;
            two[1] = (char)next;
            if ((ch == '+' && next == '+') || (ch == '+' && next == '=') ||
                (ch == '-' && next == '-') || (ch == '-' && next == '=') ||
                (ch == '&' && next == '&') || (ch == '&' && next == '=') ||
                (ch == '|' && next == '|') || (ch == '|' && next == '=') ||
                (ch == '=' && next == '=') || (ch == '!' && next == '=') ||
                (ch == '<' && (next == '<' || next == '=')) ||
                (ch == '>' && (next == '>' || next == '=')) ||
                (ch == '*' && next == '=') || (ch == '%' && next == '=') ||
                (ch == '^' && next == '=')) {
                fgetc(file);
                printToken("OPERATOR", two);
            } else {
                char s[2] = {(char)ch, '\0'};
                if (strchr(";,(){}[].:", ch))
                    printToken("DELIMITER", s);
                else
                    printToken("OPERATOR", s);
            }
            continue;
        }

        char s[2] = {(char)ch, '\0'};
        printToken("UNKNOWN", s);
    }

    fclose(file);
    return 0;
}