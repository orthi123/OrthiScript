%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

void yyerror(const char *s);
int yylex(void);
extern ASTNode *root;
%}

%union {
    int ival;
    char *sval;
    ASTNode *node;
}

%token <sval> IDENTIFIER STRING
%token <ival> NUMBER
%token PRINT INPUT IF ELSE FOR DELETE
%token EQ NEQ LE GE LT GT

%type <node> program statement_list statement assignment print_stmt input_stmt delete_stmt if_stmt for_stmt expression condition

%left '+' '-'
%left '*' '/'
%nonassoc LT GT LE GE EQ NEQ

%%

program:
    statement_list { root = $1; }
    ;

statement_list:
    statement { $$ = create_stat_list_node($1, NULL); }
    | statement statement_list { $$ = create_stat_list_node($1, $2); }
    ;

statement:
    assignment ';' { $$ = $1; }
    | print_stmt ';' { $$ = $1; }
    | input_stmt ';' { $$ = $1; }
    | delete_stmt ';' { $$ = $1; }
    | if_stmt { $$ = $1; }
    | for_stmt { $$ = $1; }
    ;

assignment:
    IDENTIFIER '=' expression { $$ = create_assign_node($1, $3); }
    ;

print_stmt:
    PRINT '(' expression ')' { $$ = create_print_node($3); }
    | PRINT '(' STRING ')' { $$ = create_print_node(create_string_node($3)); }
    ;

input_stmt:
    INPUT '(' IDENTIFIER ')' { $$ = create_input_node($3); }
    ;

delete_stmt:
    DELETE IDENTIFIER { $$ = create_delete_node($2); }
    ;

if_stmt:
    IF '(' condition ')' '{' statement_list '}' { $$ = create_if_node($3, $6, NULL); }
    | IF '(' condition ')' '{' statement_list '}' ELSE '{' statement_list '}' { $$ = create_if_node($3, $6, $10); }
    ;

for_stmt:
    FOR '(' assignment ';' condition ';' assignment ')' '{' statement_list '}' { 
        $$ = create_for_node($3, $5, $7, $10); 
    }
    ;

condition:
    expression LT expression { $$ = create_binop_node('<', $1, $3); }
    | expression GT expression { $$ = create_binop_node('>', $1, $3); }
    | expression LE expression { $$ = create_binop_node(LE, $1, $3); }
    | expression GE expression { $$ = create_binop_node(GE, $1, $3); }
    | expression EQ expression { $$ = create_binop_node(EQ, $1, $3); }
    | expression NEQ expression { $$ = create_binop_node(NEQ, $1, $3); }
    ;

expression:
    expression '+' expression { $$ = create_binop_node('+', $1, $3); }
    | expression '-' expression { $$ = create_binop_node('-', $1, $3); }
    | expression '*' expression { $$ = create_binop_node('*', $1, $3); }
    | expression '/' expression { $$ = create_binop_node('/', $1, $3); }
    | NUMBER { $$ = create_num_node($1); }
    | IDENTIFIER { $$ = create_var_node($1); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}