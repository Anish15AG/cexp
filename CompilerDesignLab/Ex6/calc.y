%{
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void yyerror(const char *s);
int yylex(void);
%}

%union {
    double num;
}

%token <num> NUMBER
%token SQRT CBRT

%type <num> expression

%left '+' '-'
%left '*' '/'
%right UMINUS

%%

input:
      input line
    |
    ;

line:
      '\n'
    | expression '\n' { printf("Result = %f\n", $1); }
    ;

expression:
      expression '+' expression { $$ = $1 + $3; }
    | expression '-' expression { $$ = $1 - $3; }
    | expression '*' expression { $$ = $1 * $3; }
    | expression '/' expression { $$ = $1 / $3; }
    | '-' expression %prec UMINUS { $$ = -$2; }
    | '(' expression ')' { $$ = $2; }
    | SQRT '(' expression ')' { $$ = sqrt($3); }
    | CBRT '(' expression ')' { $$ = cbrt($3); }
    | NUMBER { $$ = $1; }
    ;

%%

void yyerror(const char *s)
{
    printf("Error: %s\n", s);
}

int main()
{
    printf("Enter expressions:\n");
    yyparse();
    return 0;
}
