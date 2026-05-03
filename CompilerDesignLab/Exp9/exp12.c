#include <stdio.h>
#include <string.h>

#define MAX 10

int main()
{
    int n;
    char stmt[MAX][20];

    printf("Enter number of three address statements: ");
    scanf("%d",&n);

    printf("Enter the statements:\n");

    for(int i=0;i<n;i++)
        scanf("%s", stmt[i]);

    printf("\nGenerated Code:\n\n");

    for(int i=0;i<n;i++)
    {
        char *s = stmt[i];

        char result = s[0];

        if(strlen(s) == 3)  // assignment like d=u
        {
            printf("LOAD %c\n", s[2]);
            printf("STORE %c\n\n", result);
        }
        else
        {
            char arg1 = s[2];
            char op = s[3];
            char arg2 = s[4];

            printf("LOAD %c\n", arg1);

            switch(op)
            {
                case '+': printf("ADD %c\n", arg2); break;
                case '-': printf("SUB %c\n", arg2); break;
                case '*': printf("MUL %c\n", arg2); break;
                case '/': printf("DIV %c\n", arg2); break;
            }

            printf("STORE %c\n\n", result);
        }
    }

    return 0;
}