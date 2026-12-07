#include "types.h"

// Logging
void logErr(const char* msg);
void logMsg(const char* msg);

// Variables
bool setVarVal(const char* varName, const char* varVal);
bool unsetVar(const char* varName);
bool checkIfBuiltIn(const char *cmd);
int initVariables();
const char* getVarVal(const char* varName);

// Execution 
void execute(const char* input);
bool runBuiltIn(const char *cmd, char *args[]);
Command* getCommands();
Assignment* getAssignments();

// Parsing
char* parseInput(char *input);
void parseTokens(char input[]);

extern char* homedir;
extern char* user;
extern size_t homedir_length;
