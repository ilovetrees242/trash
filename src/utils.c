#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

char* homedir;
char* user;
char* hostname;
size_t homedir_length;

void logErr(const char* msg, ...){
    va_list args;
    va_start(args, msg);
    fprintf(stderr, "\033[1;31merror: \033[0m");
    vfprintf(stderr, msg, args);
    va_end(args);
}
void logMsg(const char* msg){
    va_list args;
    fprintf(stderr, "\033[1;34minfo: \033[0m");
    vfprintf(stderr, msg, args);
    va_end(args);
}

int initVariables(){
    char line[256];
    struct passwd *pw = getpwuid(geteuid());  
    FILE *hn = fopen("/etc/hostname", "r");

    if(hn == NULL){
        logErr("While initialising variables, could not read /etc/hostname file");
        exit(1);
    }
    else {
        while(fgets(line, sizeof(line), hn) != NULL){
            hostname = strdup(line);
            hostname[strlen(hostname) - 1] = '\0';
        }
    }

    homedir = strdup(pw->pw_dir);
    user = strdup(pw->pw_name);
    homedir_length = strlen(homedir);
}
