/**
 * @file scripting.h
 * @brief MyShell++ Scripting Engine - Built-in scripting language
 * @author MyShell++ Advanced Project
 * 
 * Provides a complete scripting engine with:
 * - Variables and data types
 * - Control flow (if/else, for, while)
 * - Functions
 * - Arithmetic and string operations
 */

#ifndef SCRIPTING_H
#define SCRIPTING_H

#include <stddef.h>
#include <stdint.h>

/* ==================== Data Types ==================== */

typedef enum {
    VAR_TYPE_NULL,
    VAR_TYPE_INT,
    VAR_TYPE_STRING,
    VAR_TYPE_ARRAY,
    VAR_TYPE_FUNCTION
} VarType;

/* Variable structure */
typedef struct Variable {
    char *name;
    VarType type;
    union {
        int int_value;
        char *str_value;
        void *ptr_value;
    } value;
    struct Variable *next;
} Variable;

/* Function definition */
typedef struct ScriptFunction {
    char *name;
    char **params;          /* Parameter names */
    int param_count;
    char *body;             /* Function body code */
    struct ScriptFunction *next;
} ScriptFunction;

/* ==================== AST Node Types ==================== */

typedef enum {
    AST_COMMAND,            /* External command */
    AST_ASSIGNMENT,         /* Variable assignment: x = 10 */
    AST_IF,                 /* if statement */
    AST_WHILE,              /* while loop */
    AST_FOR,                /* for loop */
    AST_FUNCTION_DEF,       /* function definition */
    AST_FUNCTION_CALL,      /* function call */
    AST_BINARY_OP,          /* Binary operation: +, -, *, /, ==, !=, etc. */
    AST_UNARY_OP,           /* Unary operation: !, -, ++ */
    AST_LITERAL,            /* Literal value: 42, "hello" */
    AST_VARIABLE,           /* Variable reference: $x */
    AST_BLOCK,              /* Code block: { ... } */
    AST_RETURN,             /* return statement */
    AST_BREAK,              /* break statement */
    AST_CONTINUE            /* continue statement */
} ASTNodeType;

/* AST Node */
typedef struct ASTNode {
    ASTNodeType type;
    union {
        struct {
            char *op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binary_op;
        
        struct {
            char *op;
            struct ASTNode *operand;
        } unary_op;
        
        struct {
            char *var_name;
            struct ASTNode *value;
        } assignment;
        
        struct {
            struct ASTNode *condition;
            struct ASTNode *then_branch;
            struct ASTNode *else_branch;
        } if_stmt;
        
        struct {
            struct ASTNode *condition;
            struct ASTNode *body;
        } while_loop;
        
        struct {
            char *var_name;
            struct ASTNode *start;
            struct ASTNode *end;
            struct ASTNode *step;
            struct ASTNode *body;
        } for_loop;
        
        struct {
            char *name;
            char **params;
            int param_count;
            struct ASTNode *body;
        } func_def;
        
        struct {
            char *name;
            struct ASTNode **args;
            int arg_count;
        } func_call;
        
        struct {
            VarType type;
            union {
                int int_val;
                char *str_val;
            } val;
        } literal;
        
        struct {
            char *name;
        } variable;
        
        struct {
            struct ASTNode **statements;
            int stmt_count;
        } block;
        
        struct {
            struct ASTNode *value;
        } return_stmt;
        
        struct {
            char **argv;
            int argc;
        } command;
    } data;
    
    struct ASTNode *next;   /* For statement lists */
} ASTNode;

/* ==================== Lexer Token Types ==================== */

typedef enum {
    TOKEN_EOF,
    TOKEN_NEWLINE,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_PLUS,             /* + */
    TOKEN_MINUS,            /* - */
    TOKEN_MULTIPLY,         /* * */
    TOKEN_DIVIDE,           /* / */
    TOKEN_MODULO,           /* % */
    TOKEN_ASSIGN,           /* = */
    TOKEN_EQUAL,            /* == */
    TOKEN_NOT_EQUAL,        /* != */
    TOKEN_LESS,             /* < */
    TOKEN_LESS_EQUAL,       /* <= */
    TOKEN_GREATER,          /* > */
    TOKEN_GREATER_EQUAL,    /* >= */
    TOKEN_AND,              /* && */
    TOKEN_OR,               /* || */
    TOKEN_NOT,              /* ! */
    TOKEN_LPAREN,           /* ( */
    TOKEN_RPAREN,           /* ) */
    TOKEN_LBRACE,           /* { */
    TOKEN_RBRACE,           /* } */
    TOKEN_LBRACKET,         /* [ */
    TOKEN_RBRACKET,         /* ] */
    TOKEN_COMMA,            /* , */
    TOKEN_SEMICOLON,        /* ; */
    TOKEN_DOLLAR,           /* $ */
    TOKEN_IF,               /* if */
    TOKEN_ELSE,             /* else */
    TOKEN_WHILE,            /* while */
    TOKEN_FOR,              /* for */
    TOKEN_IN,               /* in */
    TOKEN_FUNCTION,         /* function */
    TOKEN_RETURN,           /* return */
    TOKEN_BREAK,            /* break */
    TOKEN_CONTINUE          /* continue */
} TokenType;

typedef struct Token {
    TokenType type;
    char *value;
    int line;
    int column;
} Token;

/* Lexer state */
typedef struct Lexer {
    char *input;
    size_t pos;
    size_t length;
    int line;
    int column;
} Lexer;

/* ==================== Scripting Context ==================== */

typedef struct ScriptContext {
    Variable *variables;        /* Variable symbol table */
    ScriptFunction *functions;        /* Function symbol table */
    int return_flag;           /* Set when return is called */
    int break_flag;            /* Set when break is called */
    int continue_flag;         /* Set when continue is called */
    int last_exit_code;        /* Last command exit code */
} ScriptContext;

/* ==================== Function Prototypes ==================== */

/* Scripting context management */
ScriptContext* create_script_context(void);
void free_script_context(ScriptContext *ctx);

/* Variable management */
Variable* set_variable(ScriptContext *ctx, const char *name, VarType type, void *value);
Variable* get_variable(ScriptContext *ctx, const char *name);
void delete_variable(ScriptContext *ctx, const char *name);
void print_variables(ScriptContext *ctx);

/* ScriptFunction management */
ScriptFunction* register_function(ScriptContext *ctx, const char *name, 
                           char **params, int param_count, const char *body);
ScriptFunction* get_function(ScriptContext *ctx, const char *name);
void delete_function(ScriptContext *ctx, const char *name);
void print_functions(ScriptContext *ctx);

/* Lexer */
Lexer* create_lexer(const char *input);
void free_lexer(Lexer *lexer);
Token* next_token(Lexer *lexer);
void free_token(Token *token);

/* Parser */
ASTNode* parse_script(const char *input);
void free_ast(ASTNode *node);
void print_ast(ASTNode *node, int indent);

/* Interpreter/Evaluator */
int evaluate_ast(ScriptContext *ctx, ASTNode *node);
int execute_script(ScriptContext *ctx, const char *script);

/* Built-in scripting functions */
int builtin_script_len(ScriptContext *ctx, char **args, int argc);
int builtin_script_substr(ScriptContext *ctx, char **args, int argc);
int builtin_script_replace(ScriptContext *ctx, char **args, int argc);

/* Arithmetic operations */
int eval_arithmetic(const char *expr, int *result);

/* String operations */
char* string_concat(const char *s1, const char *s2);
int string_compare(const char *s1, const char *s2);
char* string_substring(const char *str, int start, int length);

/* Global context management */
void init_scripting_engine(void);
void cleanup_scripting_engine(void);
ScriptContext* get_global_context(void);

#endif /* SCRIPTING_H */
