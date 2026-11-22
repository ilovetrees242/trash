typedef struct Var {
    char *name;
    char *value;
} Var;
typedef struct Command {
    char *cmd;
    char *args[32];
    char *separator;
} Command;
typedef struct Assignment {
    char *name;
    char *value;
} Assignment;
