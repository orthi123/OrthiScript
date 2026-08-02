#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

ASTNode *root = NULL;
int yyparse();
extern FILE *yyin;

int main(int argc, char **argv) {
    if (argc > 1) {
        FILE *file = fopen(argv[1], "r");
        if (!file) {
            perror("Could not open file");
            return 1;
        }
        yyin = file;
    } else {
        printf("Orthiscript Interpreter\nUsage: %s <filename.os>\n", argv[0]);
        return 1;
    }

    if (yyparse() == 0) {
        execute_ast(root);
    } else {
        printf("Parsing failed.\n");
        return 1;
    }

    return 0;
}