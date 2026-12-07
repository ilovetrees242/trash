#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

char* homedir;
char* user;
size_t homedir_length;

void logErr(const char* msg){
    fprintf(stderr, "\033[1;31merror: \033[0m%s\n", msg);
}
void logMsg(const char* msg){
    fprintf(stderr, "\033[1;34minfo: \033[0m%s\n", msg);
}

int initVariables(){
    struct passwd *pw = getpwuid(geteuid());  
    homedir = strdup(pw->pw_dir);
    user = strdup(pw->pw_name);
    homedir_length = strlen(homedir);
}
