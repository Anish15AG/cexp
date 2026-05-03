%{
#include <stdio.h>

int lines = 0;
int spaces = 0;
int tabs = 0;
%}

%%

\n      { lines++; }
" "     { spaces++; }
\t      { tabs++; }

.       ;

%%

int yywrap(void)
{
    return 1;
}

int main()
{
    printf("Enter text (CTRL+D to stop input):\n");
    yylex();

    printf("\nNumber of lines = %d\n", lines);
    printf("Number of spaces = %d\n", spaces);
    printf("Number of tabs = %d\n", tabs);

    return 0;
}
