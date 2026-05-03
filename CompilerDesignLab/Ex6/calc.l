%{
#include "calc.tab.h"
#include <stdlib.h>
%}

%%

[0-9]+(\.[0-9]+)?   { yylval.num = atof(yytext); return NUMBER; }

"sqrt"              { return SQRT; }
"cbrt"              { return CBRT; }

[+\-*/()]           { return yytext[0]; }

[ \t]               ;

\n                  { return '\n'; }

.                   { printf("Invalid char: %s\n", yytext); }

%%

int yywrap(void)
{
    return 1;
}
