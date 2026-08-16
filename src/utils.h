void logErr(const char* msg);
bool setVarVal(const char* varName, const char* varVal);
bool unsetVar(const char* varName);
void execute(const char* input);
bool runBuiltIn(const char *cmd, char *args[]);
char* parseInput(char *input);
const char* getVarVal(const char* varName);
bool checkIfBuiltIn(const char *cmd);
int initVariables();

extern char* homedir;
extern char* user;
extern size_t homedir_length;
