#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <pwd.h>
#include <unistd.h>
#include <string.h>

#include "utils.h"

char exitBuffer[3];
extern char** environ;
extern char* homedir;
extern char* shellName;

bool runBuiltIn(const char *cmd, char *args[]){
    if ( strcmp(cmd, "exit") == 0 ){
        if ( args[1] != NULL ) {
            char *endp;
            int val = strtol(args[1], NULL, 10);
            exit(val);
        }
        else {
            exit(0);
        }
        return true;
    }
    else if ( strcmp(cmd, "cd") == 0 ){
        if ( args[1] != NULL ){
            chdir(args[1]);
            if(errno != 0){
                char buffer[256] = "";
                snprintf(buffer, sizeof(buffer), "trash: %s: %s", shellName, args[1], strerror(errno));
                logErr(buffer);
                snprintf(exitBuffer, sizeof(exitBuffer), "%d", errno);
                setVarVal("?", exitBuffer);
            }
        }
        else
            chdir(homedir);
        return true;
    }
    else if ( strcmp(cmd, "export") == 0){
        if ( args[1] != NULL){
            for(int i = 1; args[i] != NULL; i++){
                if(strchr(args[i], '=') != NULL){
                    char *s = strchr(args[i], '=');
                    char *v = s + 1;
                    char n[256];
                    strncpy(n, args[i], s - args[1]);
                    setenv(n, v, 1);
                }
                else {
                    if(getVarVal(args[i]) != NULL)
                        setenv(args[i], getVarVal(args[i]), 1);
                }
            }
        }
        else {
            printf("%d\n", sizeof(environ));
            for (char** env = environ; *env != NULL; env++) {
                printf("%s\n", *env);
            }
        }
        return true;
    }
    else if ( strcmp(cmd, "unset") == 0){
        if( args[1] != NULL){
            for(int i = 1; args[i] != NULL; i++){
                if(unsetVar(args[i]) == 1)
                    unsetenv(args[i]);
            }
        }
    }

    return false;
}
