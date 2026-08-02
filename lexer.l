%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.tab.h"
%}

%%

"print"         { return PRINT; }
"input"         { return INPUT; }
"if"            { return IF; }
"else"          { return ELSE; }
"for"           { return FOR; }
"delete"        { return DELETE; }

\"([^\"\\]|\\.)*\" { 
    yylval.sval = strdup(yytext); 
    return STRING; 
}

[a-zA-Z_][a-zA-Z0-9_]* { 
    yylval.sval = strdup(yytext); 
    return IDENTIFIER; 
}

[0-9]+          { 
    yylval.ival = atoi(yytext); 
    return NUMBER; 
}

"=="            { return EQ; }
"!="            { return NEQ; }
"<="            { return LE; }
">="            { return GE; }
"<"             { return LT; }
">"             { return GT; }

[ \t\n\r]+      { /* ignore whitespace */ }
.               { return yytext[0]; }

%%

int yywrap(void) {
    return 1;
}