#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <pwd.h>
#include <unistd.h>
#include <string.h>

#include "utils.h"

char exitBuffer[3];

void runBuiltIn(const char *cmd, char *args[]){
    struct passwd *pw = getpwuid(geteuid());
    const char *homedir = pw->pw_dir;
    if ( strcmp(cmd, "exit") == 0 ){
        if ( args[1] != NULL ) {
            char *endp;
            int val = strtol(args[1], NULL, 10);
            exit(val);
        }
        else {
            exit(0);
        }
    }
    else if ( strcmp(cmd, "cd") == 0 ){
        if ( args[1] != NULL ){
            if (args[1][0] == '~'){
                char buffer[256] = "";
                strcat(buffer, homedir);
                strcat(buffer, args[1] + 1);
                chdir(buffer);
            }
            else {
                chdir(args[1]);
            }
            if(errno != 0){
                char buffer[256] = "";
                snprintf(buffer, sizeof(buffer), "%s: %s", args[1], strerror(errno));
                logErr(buffer);
                snprintf(exitBuffer, sizeof(exitBuffer), "%d", errno);
                setVarVal("?", exitBuffer);
            }
        }
        else
            chdir(homedir);

    }
}
bool checkIfBuiltIn(const char* cmd){
    const char* builtins[] = {
        "exit",
        "cd"
    };
    for(int i = 0; i < sizeof(builtins) / sizeof(builtins[0]); i++){
        if(strcmp(builtins[i], cmd) == 0)
            return true;
    }
    return false;
}
