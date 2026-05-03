#include <stdio.h>
#include <string.h>

int main()
{
    char prod1[50] = "S0S1S";  // recursive part
    char prod2[50] = "01";     // non-recursive part

    char alpha[50], beta[50];

    if(prod1[0] == 'S')
        strcpy(alpha, prod1 + 1);

    strcpy(beta, prod2);

    printf("Original Grammar:\n");
    printf("S -> %s | %s\n\n", prod1, prod2);

    printf("After removing left recursion:\n");
    printf("S  -> %sS'\n", beta);
    printf("S' -> %sS' | e\n", alpha);

    return 0;
}
