#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Quadruple {
    char op[5];
    char arg1[10];
    char arg2[10];
    char result[10];
};

int isNumber(char *str) {
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

int main() {
    int n;
    printf("Enter number of quadruples: ");
    scanf("%d", &n);

    struct Quadruple q[20];
    printf("Enter quadruples in the form (op arg1 arg2 result):\n");
    for (int i = 0; i < n; i++) {
        printf("Quadruple %d: ", i + 1);
        scanf("%s %s %s %s", q[i].op, q[i].arg1, q[i].arg2, q[i].result);
    }

    printf("\nBefore Constant Folding:\n");
    printf("-----------------------------------\n");
    printf("op\targ1\targ2\tresult\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%s\t%s\t%s\t%s\n", q[i].op, q[i].arg1, q[i].arg2, q[i].result);
    }

    // Perform constant folding
    for (int i = 0; i < n; i++) {
        if (isNumber(q[i].arg1) && isNumber(q[i].arg2)) {
            int a = atoi(q[i].arg1);
            int b = atoi(q[i].arg2);
            int res;

            if (strcmp(q[i].op, "+") == 0)
                res = a + b;
            else if (strcmp(q[i].op, "-") == 0)
                res = a - b;
            else if (strcmp(q[i].op, "*") == 0)
                res = a * b;
            else if (strcmp(q[i].op, "/") == 0)
                res = a / b;
            else
                continue;

            sprintf(q[i].op, "=");
            sprintf(q[i].arg1, "%d", res);
            strcpy(q[i].arg2, "-");
        }
    }

    printf("\nAfter Constant Folding:\n");
    printf("-----------------------------------\n");
    printf("op\targ1\targ2\tresult\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%s\t%s\t%s\t%s\n", q[i].op, q[i].arg1, q[i].arg2, q[i].result);
    }

    return 0;
}
