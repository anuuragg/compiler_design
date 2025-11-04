#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int isKeyword(char *word) {
    char keywords[][10] = {"int", "float", "return", "if", "else", "for", "while", "do", "main"};
    int n = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < n; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int main() {
    FILE *fp;
    char ch, buffer[50];
    int i = 0, lines = 0;

    fp = fopen("sample.c", "r");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return 0;
    }

    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n')
            lines++;

        if (isalnum(ch) || ch == '.' || ch == '_') {
            buffer[i++] = ch;
        } else {
            if (i > 0) {
                buffer[i] = '\0';
                i = 0;

                if (isKeyword(buffer))
                    printf("Keyword: %s\n", buffer);
                else if (isalpha(buffer[0]) || buffer[0] == '_')
                    printf("Identifier: %s\n", buffer);
                else if (strchr(buffer, '.'))
                    printf("Float Constant: %s\n", buffer);
                else
                    printf("Integer Constant: %s\n", buffer);
            }

            if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=')
                printf("Operator: %c\n", ch);
            else if (ch == ';' || ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == ',')
                printf("Unknown Symbol: %c\n", ch);
        }
    }

    fclose(fp);
    printf("\nTotal Lines: %d\n", lines);
    return 0;
}
