void logErr(const char* msg);
void setVarVal(const char* varName, const char* varVal);
void execute(const char* input);
void runBuiltIn(const char *cmd, char *args[]);
char* parseInput(char *input);
const char* getVarVal(const char* varName);
bool checkIfBuiltIn(const char *cmd);
