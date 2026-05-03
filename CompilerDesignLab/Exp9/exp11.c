#include <stdio.h>
#include <string.h>

#define MAX 10

int main()
{
    int n;
    char stmt[MAX][20];

    char op[MAX], arg1[MAX], arg2[MAX], result[MAX];

    printf("Enter number of statements: ");
    scanf("%d",&n);

    printf("Enter the statements:\n");
    for(int i=0;i<n;i++)
        scanf("%s", stmt[i]);

    // Parse statements
    for(int i=0;i<n;i++)
    {
        char *s = stmt[i];

        result[i] = s[0];
        arg1[i] = s[2];
        op[i] = s[3];
        arg2[i] = s[4];
    }

    // Quadruple
    printf("\nQuadruple Representation\n");
    printf("Op\tArg1\tArg2\tResult\n");

    for(int i=0;i<n;i++)
    {
        printf("%c\t%c\t%c\t%c\n", op[i], arg1[i], arg2[i], result[i]);
    }

    // Triple
    printf("\nTriple Representation\n");
    printf("Index\tOp\tArg1\tArg2\n");

    for(int i=0;i<n;i++)
    {
        printf("%d\t%c\t%c\t%c\n", i, op[i], arg1[i], arg2[i]);
    }

    // Indirect Triple
    printf("\nIndirect Triple Representation\n");
    printf("Pointer\tIndex\n");

    for(int i=0;i<n;i++)
    {
        printf("%d\t%d\n", i, i);
    }

    return 0;
}