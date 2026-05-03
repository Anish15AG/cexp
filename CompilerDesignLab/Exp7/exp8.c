#include <stdio.h>

int main()
{
    printf("Grammar after removing left recursion:\n");
    printf("S  -> aS'\n");
    printf("S' -> +SS' | *SS' | e\n\n");

    printf("FIRST sets:\n");
    printf("FIRST(S) = { a }\n");
    printf("FIRST(S') = { +, *, e }\n\n");

    printf("FOLLOW sets:\n");
    printf("FOLLOW(S) = { $, +, * }\n");
    printf("FOLLOW(S') = { $, +, * }\n\n");

    printf("Predictive Parsing Table:\n\n");

    printf("\t a\t +\t *\t $\n");
    printf("S\t S->aS'\t \t \t \n");
    printf("S'\t \t S'->+SS'\t S'->*SS'\t S'->e\n");

    return 0;
}