#ifndef AST_H
#define AST_H

typedef enum {
    NODE_STMT_LIST,
    NODE_ASSIGN,
    NODE_PRINT,
    NODE_INPUT,
    NODE_DELETE,
    NODE_IF,
    NODE_FOR,
    NODE_BINOP,
    NODE_VAR,
    NODE_NUM,
    NODE_STRING
} NodeType;

typedef struct ASTNode {
    NodeType type;
    char *name;
    int value;
    int op;
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *third; // For 'for' loop update statement
} ASTNode;

ASTNode* create_stat_list_node(ASTNode *left, ASTNode *right);
ASTNode* create_assign_node(char *name, ASTNode *expr);
ASTNode* create_print_node(ASTNode *expr);
ASTNode* create_string_node(char *str);
ASTNode* create_input_node(char *name);
ASTNode* create_delete_node(char *name);
ASTNode* create_if_node(ASTNode *cond, ASTNode *then_branch, ASTNode *else_branch);
ASTNode* create_for_node(ASTNode *init, ASTNode *cond, ASTNode *update, ASTNode *body);
ASTNode* create_binop_node(int op, ASTNode *left, ASTNode *right);
ASTNode* create_num_node(int value);
ASTNode* create_var_node(char *name);

void execute_ast(ASTNode *node);
int get_variable(char *name);
void set_variable(char *name, int value);

#endif