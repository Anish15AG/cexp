#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 10

char productions[MAX][20];
char first[MAX][20], follow[MAX][20];
char nonTerminals[MAX];
int n, firstCount[MAX], followCount[MAX];

int isNonTerminal(char c)
{
    return isupper(c);
}

int indexOf(char c)
{
    for(int i=0;i<n;i++)
        if(nonTerminals[i]==c)
            return i;
    return -1;
}

void add(char set[MAX][20], int count[], int idx, char val)
{
    for(int i=0;i<count[idx];i++)
        if(set[idx][i]==val)
            return;
    set[idx][count[idx]++] = val;
}

void computeFirst()
{
    for(int i=0;i<n;i++)
    {
        char symbol = productions[i][0];
        char next = productions[i][2];
        int idx = indexOf(symbol);

        if(!isNonTerminal(next))
            add(first, firstCount, idx, next);
        else
        {
            int nextIdx = indexOf(next);
            for(int j=0;j<firstCount[nextIdx];j++)
                add(first, firstCount, idx, first[nextIdx][j]);
        }
    }
}

void computeFollow()
{
    add(follow, followCount, 0, '$'); // start symbol

    for(int i=0;i<n;i++)
    {
        for(int j=2; productions[i][j]!='\0'; j++)
        {
            char curr = productions[i][j];

            if(isNonTerminal(curr))
            {
                int idx = indexOf(curr);
                char next = productions[i][j+1];

                if(next!='\0')
                {
                    if(!isNonTerminal(next))
                        add(follow, followCount, idx, next);
                }
                else
                {
                    int lhsIdx = indexOf(productions[i][0]);
                    for(int k=0;k<followCount[lhsIdx];k++)
                        add(follow, followCount, idx, follow[lhsIdx][k]);
                }
            }
        }
    }
}

int main()
{
    printf("Enter number of productions: ");
    scanf("%d",&n);

    printf("Enter productions:\n");
    for(int i=0;i<n;i++)
    {
        scanf("%s",productions[i]);
        nonTerminals[i]=productions[i][0];
        firstCount[i]=0;
        followCount[i]=0;
    }

    computeFirst();
    computeFollow();

    printf("\nFIRST sets:\n");
    for(int i=0;i<n;i++)
    {
        printf("FIRST(%c) = { ", nonTerminals[i]);
        for(int j=0;j<firstCount[i];j++)
            printf("%c ", first[i][j]);
        printf("}\n");
    }

    printf("\nFOLLOW sets:\n");
    for(int i=0;i<n;i++)
    {
        printf("FOLLOW(%c) = { ", nonTerminals[i]);
        for(int j=0;j<followCount[i];j++)
            printf("%c ", follow[i][j]);
        printf("}\n");
    }

    return 0;
}