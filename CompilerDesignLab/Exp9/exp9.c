#include <stdio.h>
#include <string.h>

int main() {
    int n, i = 0, j;
    char stack[100] = "$"; 
    char input[100], raw[100];
    char prod[10][20];
    char startSymbol;

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (e.g., S->a):\n");
    for (j = 0; j < n; j++)
        scanf("%s", prod[j]);

    startSymbol = prod[0][0];

    printf("Enter input string: ");
    getchar(); 
    fgets(raw, 100, stdin);

    int k = 0;
    for (j = 0; raw[j] != '\0'; j++) {
        if (raw[j] != ' ' && raw[j] != '\n') input[k++] = raw[j];
    }
    input[k] = '\0';
    strcat(input, "$");

    printf("\n%-15s %-15s %-15s\n", "Stack", "Input", "Action");
    printf("------------------------------------------------\n");

    while (1) {
        int reduced = 0;

        // 1. Try to REDUCE (Check top of stack against all RHS)
        for (j = 0; j < n; j++) {
            char *rhs = prod[j] + 3; // Skip "S->"
            int rhsLen = strlen(rhs);
            int stackLen = strlen(stack);

            // If the top of the stack matches the RHS of a production
            if (stackLen >= rhsLen && strcmp(stack + stackLen - rhsLen, rhs) == 0) {
                // Reduce: Replace RHS with LHS
                stack[stackLen - rhsLen] = prod[j][0]; 
                stack[stackLen - rhsLen + 1] = '\0';
                
                printf("%-15s %-15s Reduce %s\n", stack, input + i, prod[j]);
                reduced = 1;
                break; // Rule found, start over to check for more reductions
            }
        }

        if (reduced) continue;

        // 2. Try to ACCEPT
        if (stack[0] == '$' && stack[1] == startSymbol && stack[2] == '\0' && input[i] == '$') {
            printf("%-15s %-15s Accept\n", stack, "$");
            break;
        }

        // 3. Try to SHIFT
        if (input[i] != '$') {
            int len = strlen(stack);
            stack[len] = input[i];
            stack[len + 1] = '\0';
            printf("%-15s %-15s Shift %c\n", stack, input + i + 1, input[i]);
            i++;
        } else {
            // No more reductions possible and no more input
            printf("%-15s %-15s Rejected\n", stack, input+i);
            break;
        }
    }
    return 0;
}