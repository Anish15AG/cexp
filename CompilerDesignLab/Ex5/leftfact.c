#include <stdio.h>
#include <string.h>

int main()
{
    char prod1[50] = "iEtS";
    char prod2[50] = "iEtSeS";
    char prod3[50] = "a";

    char prefix[50] = "";
    int i = 0;

    while(prod1[i] && prod2[i] && prod1[i] == prod2[i])
    {
        prefix[i] = prod1[i];
        i++;
    }
    prefix[i] = '\0';

    printf("Original Grammar:\n");
    printf("S -> %s | %s | %s\n", prod1, prod2, prod3);
    printf("E -> b\n\n");

    printf("After Left Factoring:\n");
    printf("S  -> %sS' | %s\n", prefix, prod3);
    printf("S' -> %s | e\n", prod2 + i);
    printf("E  -> b\n");

    return 0;
}
