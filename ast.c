#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

#define MAX_VARS 100

typedef struct {
    char name[50];
    int value;
} Variable;

Variable symbol_table[MAX_VARS];
int var_count = 0;

int get_variable(char *name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return symbol_table[i].value;
        }
    }
    return 0; // Default 0 if not found
}

void set_variable(char *name, int value) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            symbol_table[i].value = value;
            return;
        }
    }
    if (var_count < MAX_VARS) {
        strcpy(symbol_table[var_count].name, name);
        symbol_table[var_count].value = value;
        var_count++;
    }
}

// Function to evaluate expressions and conditions
int evaluate_expr(ASTNode *node) {
    if (!node) return 0;

    switch (node->type) {
        case NODE_NUM:
            return node->value;
        case NODE_VAR:
            return get_variable(node->name);
        case NODE_BINOP: {
            int left_val = evaluate_expr(node->left);
            int right_val = evaluate_expr(node->right);

            switch (node->op) {
                case '+': return left_val + right_val;
                case '-': return left_val - right_val;
                case '*': return left_val * right_val;
                case '/': return right_val != 0 ? left_val / right_val : 0;
                case '<': return left_val < right_val;
                case '>': return left_val > right_val;
                case LE:  return left_val <= right_val;
                case GE:  return left_val >= right_val;
                case EQ:  return left_val == right_val;
                case NEQ: return left_val != right_val;
                default:  return 0;
            }
        }
        default:
            return 0;
    }
}

ASTNode* create_stat_list_node(ASTNode *left, ASTNode *right) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_STMT_LIST;
    node->left = left;
    node->right = right;
    return node;
}

ASTNode* create_assign_node(char *name, ASTNode *expr) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_ASSIGN;
    node->name = name;
    node->left = expr;
    return node;
}

ASTNode* create_print_node(ASTNode *expr) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_PRINT;
    node->left = expr;
    return node;
}

ASTNode* create_string_node(char *str) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_STRING;
    node->name = str;
    return node;
}

ASTNode* create_input_node(char *name) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_INPUT;
    node->name = name;
    return node;
}

ASTNode* create_delete_node(char *name) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_DELETE;
    node->name = name;
    return node;
}

ASTNode* create_if_node(ASTNode *cond, ASTNode *then_branch, ASTNode *else_branch) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_IF;
    node->left = cond;
    node->right = then_branch;
    node->third = else_branch;
    return node;
}

ASTNode* create_for_node(ASTNode *init, ASTNode *cond, ASTNode *update, ASTNode *body) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_FOR;
    node->left = init;
    node->right = cond;
    node->third = update;
    node->name = (char*)body; // Storing body pointer safely
    return node;
}

ASTNode* create_binop_node(int op, ASTNode *left, ASTNode *right) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_BINOP;
    node->op = op;
    node->left = left;
    node->right = right;
    return node;
}

ASTNode* create_num_node(int value) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_NUM;
    node->value = value;
    return node;
}

ASTNode* create_var_node(char *name) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = NODE_VAR;
    node->name = name;
    return node;
}

void execute_ast(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case NODE_STMT_LIST:
            execute_ast(node->left);
            execute_ast(node->right);
            break;

        case NODE_ASSIGN: {
            int val = evaluate_expr(node->left);
            set_variable(node->name, val);
            break;
        }

        case NODE_PRINT: {
            if (node->left->type == NODE_STRING) {
                char *s = node->left->name;
                int len = strlen(s);
                if (len >= 2 && s[0] == '"' && s[len - 1] == '"') {
                    s[len - 1] = '\0';
                    s++;
                }
                printf("%s\n", s);
            } else {
                int val = evaluate_expr(node->left);
                printf("%d\n", val);
            }
            break;
        }

        case NODE_INPUT: {
            int val;
            printf("Enter value for %s: ", node->name);
            scanf("%d", &val);
            set_variable(node->name, val);
            break;
        }

        case NODE_DELETE: {
            set_variable(node->name, 0);
            printf("Deleted variable: %s\n", node->name);
            break;
        }

        case NODE_IF: {
            if (evaluate_expr(node->left)) {
                execute_ast(node->right);
            } else if (node->third) {
                execute_ast(node->third);
            }
            break;
        }

        case NODE_FOR: {
            execute_ast(node->left); // Initialization
            while (evaluate_expr(node->right)) { // Condition
                execute_ast((ASTNode*)node->name); // Body
                execute_ast(node->third); // Update
            }
            break;
        }

        default:
            break;
    }
}