/**
 * @file scripting.c
 * @brief MyShell++ Scripting Engine Implementation
 * @author MyShell++ Advanced Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scripting.h"

/* Global scripting context */
static ScriptContext *global_ctx = NULL;

/* ==================== Context Management ==================== */

ScriptContext* create_script_context(void) {
    ScriptContext *ctx = (ScriptContext*)calloc(1, sizeof(ScriptContext));
    if (ctx == NULL) {
        perror("malloc");
        return NULL;
    }
    
    ctx->variables = NULL;
    ctx->functions = NULL;
    ctx->return_flag = 0;
    ctx->break_flag = 0;
    ctx->continue_flag = 0;
    ctx->last_exit_code = 0;
    
    return ctx;
}

void free_script_context(ScriptContext *ctx) {
    if (ctx == NULL) return;
    
    // Free variables
    Variable *var = ctx->variables;
    while (var != NULL) {
        Variable *next = var->next;
        if (var->name) free(var->name);
        if (var->type == VAR_TYPE_STRING && var->value.str_value) {
            free(var->value.str_value);
        }
        free(var);
        var = next;
    }
    
    // Free functions
    ScriptFunction *func = ctx->functions;
    while (func != NULL) {
        ScriptFunction *next = func->next;
        if (func->name) free(func->name);
        if (func->body) free(func->body);
        if (func->params) {
            for (int i = 0; i < func->param_count; i++) {
                free(func->params[i]);
            }
            free(func->params);
        }
        free(func);
        func = next;
    }
    
    free(ctx);
}

/* ==================== Variable Management ==================== */

Variable* set_variable(ScriptContext *ctx, const char *name, VarType type, void *value) {
    if (ctx == NULL || name == NULL) return NULL;
    
    // Check if variable exists
    Variable *var = get_variable(ctx, name);
    if (var != NULL) {
        // Update existing variable
        if (var->type == VAR_TYPE_STRING && var->value.str_value) {
            free(var->value.str_value);
        }
        
        var->type = type;
        if (type == VAR_TYPE_INT) {
            var->value.int_value = *(int*)value;
        } else if (type == VAR_TYPE_STRING) {
            var->value.str_value = strdup((char*)value);
        }
        return var;
    }
    
    // Create new variable
    var = (Variable*)calloc(1, sizeof(Variable));
    if (var == NULL) {
        perror("malloc");
        return NULL;
    }
    
    var->name = strdup(name);
    var->type = type;
    
    if (type == VAR_TYPE_INT) {
        var->value.int_value = *(int*)value;
    } else if (type == VAR_TYPE_STRING) {
        var->value.str_value = strdup((char*)value);
    }
    
    // Add to linked list
    var->next = ctx->variables;
    ctx->variables = var;
    
    return var;
}

Variable* get_variable(ScriptContext *ctx, const char *name) {
    if (ctx == NULL || name == NULL) return NULL;
    
    Variable *var = ctx->variables;
    while (var != NULL) {
        if (strcmp(var->name, name) == 0) {
            return var;
        }
        var = var->next;
    }
    
    return NULL;
}

void delete_variable(ScriptContext *ctx, const char *name) {
    if (ctx == NULL || name == NULL) return;
    
    Variable *var = ctx->variables;
    Variable *prev = NULL;
    
    while (var != NULL) {
        if (strcmp(var->name, name) == 0) {
            if (prev == NULL) {
                ctx->variables = var->next;
            } else {
                prev->next = var->next;
            }
            
            if (var->name) free(var->name);
            if (var->type == VAR_TYPE_STRING && var->value.str_value) {
                free(var->value.str_value);
            }
            free(var);
            return;
        }
        prev = var;
        var = var->next;
    }
}

void print_variables(ScriptContext *ctx) {
    if (ctx == NULL) return;
    
    printf("\n=== Scripting Variables ===\n");
    Variable *var = ctx->variables;
    while (var != NULL) {
        printf("  %s = ", var->name);
        if (var->type == VAR_TYPE_INT) {
            printf("%d", var->value.int_value);
        } else if (var->type == VAR_TYPE_STRING) {
            printf("\"%s\"", var->value.str_value);
        }
        printf("\n");
        var = var->next;
    }
    printf("\n");
}

/* ==================== Function Management ==================== */

ScriptFunction* register_function(ScriptContext *ctx, const char *name,
                           char **params, int param_count, const char *body) {
    if (ctx == NULL || name == NULL || body == NULL) return NULL;
    
    // Check if function exists
    ScriptFunction *func = get_function(ctx, name);
    if (func != NULL) {
        // Update existing function
        if (func->body) free(func->body);
        func->body = strdup(body);
        
        // Update parameters
        if (func->params) {
            for (int i = 0; i < func->param_count; i++) {
                free(func->params[i]);
            }
            free(func->params);
        }
        
        func->param_count = param_count;
        if (param_count > 0) {
            func->params = (char**)malloc(param_count * sizeof(char*));
            for (int i = 0; i < param_count; i++) {
                func->params[i] = strdup(params[i]);
            }
        }
        
        return func;
    }
    
    // Create new function
    func = (ScriptFunction*)calloc(1, sizeof(ScriptFunction));
    if (func == NULL) {
        perror("malloc");
        return NULL;
    }
    
    func->name = strdup(name);
    func->body = strdup(body);
    func->param_count = param_count;
    
    if (param_count > 0) {
        func->params = (char**)malloc(param_count * sizeof(char*));
        for (int i = 0; i < param_count; i++) {
            func->params[i] = strdup(params[i]);
        }
    }
    
    // Add to linked list
    func->next = ctx->functions;
    ctx->functions = func;
    
    return func;
}

ScriptFunction* get_function(ScriptContext *ctx, const char *name) {
    if (ctx == NULL || name == NULL) return NULL;
    
    ScriptFunction *func = ctx->functions;
    while (func != NULL) {
        if (strcmp(func->name, name) == 0) {
            return func;
        }
        func = func->next;
    }
    
    return NULL;
}

void delete_function(ScriptContext *ctx, const char *name) {
    if (ctx == NULL || name == NULL) return;
    
    ScriptFunction *func = ctx->functions;
    ScriptFunction *prev = NULL;
    
    while (func != NULL) {
        if (strcmp(func->name, name) == 0) {
            if (prev == NULL) {
                ctx->functions = func->next;
            } else {
                prev->next = func->next;
            }
            
            if (func->name) free(func->name);
            if (func->body) free(func->body);
            if (func->params) {
                for (int i = 0; i < func->param_count; i++) {
                    free(func->params[i]);
                }
                free(func->params);
            }
            free(func);
            return;
        }
        prev = func;
        func = func->next;
    }
}

void print_functions(ScriptContext *ctx) {
    if (ctx == NULL) return;
    
    printf("\n=== Defined Functions ===\n");
    ScriptFunction *func = ctx->functions;
    while (func != NULL) {
        printf("  function %s(", func->name);
        for (int i = 0; i < func->param_count; i++) {
            printf("%s", func->params[i]);
            if (i < func->param_count - 1) printf(", ");
        }
        printf(") { %s }\n", func->body);
        func = func->next;
    }
    printf("\n");
}

/* ==================== Lexer Implementation ==================== */

Lexer* create_lexer(const char *input) {
    if (input == NULL) return NULL;
    
    Lexer *lexer = (Lexer*)malloc(sizeof(Lexer));
    if (lexer == NULL) {
        perror("malloc");
        return NULL;
    }
    
    lexer->input = strdup(input);
    lexer->pos = 0;
    lexer->length = strlen(input);
    lexer->line = 1;
    lexer->column = 1;
    
    return lexer;
}

void free_lexer(Lexer *lexer) {
    if (lexer == NULL) return;
    if (lexer->input) free(lexer->input);
    free(lexer);
}

static void skip_whitespace(Lexer *lexer) {
    while (lexer->pos < lexer->length) {
        char c = lexer->input[lexer->pos];
        if (c == ' ' || c == '\t' || c == '\r') {
            lexer->pos++;
            lexer->column++;
        } else if (c == '\n') {
            lexer->pos++;
            lexer->line++;
            lexer->column = 1;
        } else if (c == '#') {
            // Skip comment
            while (lexer->pos < lexer->length && lexer->input[lexer->pos] != '\n') {
                lexer->pos++;
            }
        } else {
            break;
        }
    }
}

static Token* create_token(TokenType type, const char *value, int line, int col) {
    Token *token = (Token*)malloc(sizeof(Token));
    if (token == NULL) {
        perror("malloc");
        return NULL;
    }
    
    token->type = type;
    token->value = value ? strdup(value) : NULL;
    token->line = line;
    token->column = col;
    
    return token;
}

void free_token(Token *token) {
    if (token == NULL) return;
    if (token->value) free(token->value);
    free(token);
}

Token* next_token(Lexer *lexer) {
    if (lexer == NULL) return NULL;
    
    skip_whitespace(lexer);
    
    if (lexer->pos >= lexer->length) {
        return create_token(TOKEN_EOF, NULL, lexer->line, lexer->column);
    }
    
    char c = lexer->input[lexer->pos];
    int line = lexer->line;
    int col = lexer->column;
    
    // Single character tokens
    if (c == '(') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_LPAREN, "(", line, col);
    }
    if (c == ')') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_RPAREN, ")", line, col);
    }
    if (c == '{') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_LBRACE, "{", line, col);
    }
    if (c == '}') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_RBRACE, "}", line, col);
    }
    if (c == '[') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_LBRACKET, "[", line, col);
    }
    if (c == ']') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_RBRACKET, "]", line, col);
    }
    if (c == ',') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_COMMA, ",", line, col);
    }
    if (c == ';') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_SEMICOLON, ";", line, col);
    }
    if (c == '$') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_DOLLAR, "$", line, col);
    }
    if (c == '+') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_PLUS, "+", line, col);
    }
    if (c == '-') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_MINUS, "-", line, col);
    }
    if (c == '*') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_MULTIPLY, "*", line, col);
    }
    if (c == '/') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_DIVIDE, "/", line, col);
    }
    if (c == '%') {
        lexer->pos++;
        lexer->column++;
        return create_token(TOKEN_MODULO, "%", line, col);
    }
    
    // Multi-character operators
    if (c == '=') {
        lexer->pos++;
        lexer->column++;
        if (lexer->pos < lexer->length && lexer->input[lexer->pos] == '=') {
            lexer->pos++;
            lexer->column++;
            return create_token(TOKEN_EQUAL, "==", line, col);
        }
        return create_token(TOKEN_ASSIGN, "=", line, col);
    }
    
    if (c == '!') {
        lexer->pos++;
        lexer->column++;
        if (lexer->pos < lexer->length && lexer->input[lexer->pos] == '=') {
            lexer->pos++;
            lexer->column++;
            return create_token(TOKEN_NOT_EQUAL, "!=", line, col);
        }
        return create_token(TOKEN_NOT, "!", line, col);
    }
    
    if (c == '<') {
        lexer->pos++;
        lexer->column++;
        if (lexer->pos < lexer->length && lexer->input[lexer->pos] == '=') {
            lexer->pos++;
            lexer->column++;
            return create_token(TOKEN_LESS_EQUAL, "<=", line, col);
        }
        return create_token(TOKEN_LESS, "<", line, col);
    }
    
    if (c == '>') {
        lexer->pos++;
        lexer->column++;
        if (lexer->pos < lexer->length && lexer->input[lexer->pos] == '=') {
            lexer->pos++;
            lexer->column++;
            return create_token(TOKEN_GREATER_EQUAL, ">=", line, col);
        }
        return create_token(TOKEN_GREATER, ">", line, col);
    }
    
    if (c == '&') {
        lexer->pos++;
        lexer->column++;
        if (lexer->pos < lexer->length && lexer->input[lexer->pos] == '&') {
            lexer->pos++;
            lexer->column++;
            return create_token(TOKEN_AND, "&&", line, col);
        }
        return create_token(TOKEN_EOF, NULL, line, col); // Error
    }
    
    if (c == '|') {
        lexer->pos++;
        lexer->column++;
        if (lexer->pos < lexer->length && lexer->input[lexer->pos] == '|') {
            lexer->pos++;
            lexer->column++;
            return create_token(TOKEN_OR, "||", line, col);
        }
        return create_token(TOKEN_EOF, NULL, line, col); // Error
    }
    
    // String literals
    if (c == '"' || c == '\'') {
        char quote = c;
        lexer->pos++;
        lexer->column++;
        size_t start = lexer->pos;
        
        while (lexer->pos < lexer->length && lexer->input[lexer->pos] != quote) {
            if (lexer->input[lexer->pos] == '\\') {
                lexer->pos++; // Skip escape character
                lexer->column++;
            }
            lexer->pos++;
            lexer->column++;
        }
        
        size_t len = lexer->pos - start;
        char *str = (char*)malloc(len + 1);
        if (len > 0) {
            memcpy(str, &lexer->input[start], len);
        }
        str[len] = '\0';
        
        if (lexer->pos < lexer->length) {
            lexer->pos++; // Skip closing quote
            lexer->column++;
        }
        
        Token *token = create_token(TOKEN_STRING, str, line, col);
        free(str);
        return token;
    }
    
    // Numbers
    if (isdigit(c)) {
        size_t start = lexer->pos;
        while (lexer->pos < lexer->length && isdigit(lexer->input[lexer->pos])) {
            lexer->pos++;
            lexer->column++;
        }
        
        size_t len = lexer->pos - start;
        char *num = (char*)malloc(len + 1);
        memcpy(num, &lexer->input[start], len);
        num[len] = '\0';
        
        Token *token = create_token(TOKEN_NUMBER, num, line, col);
        free(num);
        return token;
    }
    
    // Identifiers and keywords
    if (isalpha(c) || c == '_') {
        size_t start = lexer->pos;
        while (lexer->pos < lexer->length && 
               (isalnum(lexer->input[lexer->pos]) || lexer->input[lexer->pos] == '_')) {
            lexer->pos++;
            lexer->column++;
        }
        
        size_t len = lexer->pos - start;
        char *id = (char*)malloc(len + 1);
        memcpy(id, &lexer->input[start], len);
        id[len] = '\0';
        
        // Check for keywords
        TokenType type = TOKEN_IDENTIFIER;
        if (strcmp(id, "if") == 0) type = TOKEN_IF;
        else if (strcmp(id, "else") == 0) type = TOKEN_ELSE;
        else if (strcmp(id, "while") == 0) type = TOKEN_WHILE;
        else if (strcmp(id, "for") == 0) type = TOKEN_FOR;
        else if (strcmp(id, "in") == 0) type = TOKEN_IN;
        else if (strcmp(id, "function") == 0) type = TOKEN_FUNCTION;
        else if (strcmp(id, "return") == 0) type = TOKEN_RETURN;
        else if (strcmp(id, "break") == 0) type = TOKEN_BREAK;
        else if (strcmp(id, "continue") == 0) type = TOKEN_CONTINUE;
        
        Token *token = create_token(type, id, line, col);
        free(id);
        return token;
    }
    
    // Unknown character
    lexer->pos++;
    lexer->column++;
    return create_token(TOKEN_EOF, NULL, line, col);
}

/* ==================== String Operations ==================== */

char* string_concat(const char *s1, const char *s2) {
    if (s1 == NULL || s2 == NULL) return NULL;
    
    size_t len = strlen(s1) + strlen(s2) + 1;
    char *result = (char*)malloc(len);
    if (result == NULL) {
        perror("malloc");
        return NULL;
    }
    
    strcpy(result, s1);
    strcat(result, s2);
    return result;
}

int string_compare(const char *s1, const char *s2) {
    if (s1 == NULL || s2 == NULL) return -1;
    return strcmp(s1, s2);
}

char* string_substring(const char *str, int start, int length) {
    if (str == NULL || start < 0 || length < 0) return NULL;
    
    int str_len = strlen(str);
    if (start >= str_len) return strdup("");
    
    if (start + length > str_len) {
        length = str_len - start;
    }
    
    char *result = (char*)malloc(length + 1);
    if (result == NULL) {
        perror("malloc");
        return NULL;
    }
    
    strncpy(result, str + start, length);
    result[length] = '\0';
    return result;
}

/* ==================== Arithmetic Evaluation ==================== */

int eval_arithmetic(const char *expr, int *result) {
    if (expr == NULL || result == NULL) return -1;
    
    // Simple arithmetic parser (supports +, -, *, /, %)
    // This is a simplified implementation
    
    *result = 0;
    int num = 0;
    char op = '+';
    int i = 0;
    
    while (expr[i] != '\0') {
        if (isdigit(expr[i])) {
            num = num * 10 + (expr[i] - '0');
        } else if (expr[i] == '+' || expr[i] == '-' || 
                   expr[i] == '*' || expr[i] == '/' || expr[i] == '%') {
            if (op == '+') *result += num;
            else if (op == '-') *result -= num;
            else if (op == '*') *result *= num;
            else if (op == '/') *result /= num;
            else if (op == '%') *result %= num;
            
            num = 0;
            op = expr[i];
        }
        i++;
    }
    
    // Apply last operation
    if (op == '+') *result += num;
    else if (op == '-') *result -= num;
    else if (op == '*') *result *= num;
    else if (op == '/') *result /= num;
    else if (op == '%') *result %= num;
    
    return 0;
}

/* ==================== Script Execution (Placeholder) ==================== */

int execute_script(ScriptContext *ctx, const char *script) {
    if (ctx == NULL || script == NULL) return -1;
    
    // This is a placeholder for full script execution
    // In a complete implementation, this would:
    // 1. Parse the script into AST
    // 2. Evaluate the AST
    // 3. Handle control flow, functions, etc.
    
    printf("Executing script: %s\n", script);
    return 0;
}

/* ==================== AST Placeholders ==================== */

ASTNode* parse_script(const char *input) {
    (void)input;
    // Placeholder for full AST parser
    return NULL;
}

void free_ast(ASTNode *node) {
    (void)node;
    // Placeholder
}

void print_ast(ASTNode *node, int indent) {
    (void)node;
    (void)indent;
    // Placeholder
}

int evaluate_ast(ScriptContext *ctx, ASTNode *node) {
    (void)ctx;
    (void)node;
    // Placeholder
    return 0;
}

/* ==================== Initialize Global Context ==================== */

void init_scripting_engine(void) {
    if (global_ctx == NULL) {
        global_ctx = create_script_context();
    }
}

void cleanup_scripting_engine(void) {
    if (global_ctx != NULL) {
        free_script_context(global_ctx);
        global_ctx = NULL;
    }
}

ScriptContext* get_global_context(void) {
    return global_ctx;
}
