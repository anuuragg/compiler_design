#include <stdio.h>
#include <string.h>

struct expr {
    char result[10];
    char op1[10];
    char op2[10];
    char operator;
};

int main() {
    int n;
    printf("Enter number of expressions: ");
    scanf("%d", &n);

    struct expr e[20];

    for (int i = 0; i < n; i++) {
        printf("Enter expression %d (format: result operand1 operator operand2): ", i + 1);
        scanf("%s %s %c %s", e[i].result, e[i].op1, &e[i].operator, e[i].op2);
    }

    printf("\n---- Intermediate Code Before Optimization ----\n");
    for (int i = 0; i < n; i++)
        printf("%s = %s %c %s\n", e[i].result, e[i].op1, e[i].operator, e[i].op2);

    // Common Subexpression Elimination
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(e[i].op1, e[j].op1) == 0 &&
                strcmp(e[i].op2, e[j].op2) == 0 &&
                e[i].operator == e[j].operator) {
                printf("\nEliminating common subexpression in: %s\n", e[j].result);
                strcpy(e[j].op1, e[i].result);
                strcpy(e[j].op2, "");
                e[j].operator = '\0'; // mark as replaced
            }
        }
    }

    printf("\n---- Optimized Code After CSE ----\n");
    for (int i = 0; i < n; i++) {
        if (e[i].operator != '\0')
            printf("%s = %s %c %s\n", e[i].result, e[i].op1, e[i].operator, e[i].op2);
        else
            printf("%s = %s\n", e[i].result, e[i].op1);
    }

    return 0;
}
