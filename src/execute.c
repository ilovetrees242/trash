#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

#include "types.h"
#include "utils.h"

typedef struct Command {
    char *cmd;
    char *args[32];
    char *separator;
} Command;
typedef struct Assignment {
    char *name;
    char *value;
} Assignment;

Command cmds[256];
Assignment assignments[256];

void parseTokens(char input[]);

void execute(const char* input){ 
    int status;
    char exitBuffer[4] = ""; 
    char errBuffer[256] = "";
   
    parseTokens(strdup(input));
    // mkdir -p test && cd test
    for(int i = 0; cmds[i].cmd != NULL; i++){
        if(!runBuiltIn(cmds[i].cmd, cmds[i].args)){
            pid_t pid = fork();
            if ( pid == 0 ){
                execvp(cmds[i].cmd, cmds[i].args);
                if(errno == 2){
                    snprintf(errBuffer, sizeof(errBuffer), "%s: command not found", cmds[i].cmd);
                    logErr(errBuffer);
                    exit(127);
                }
            }
            else {
                waitpid(pid, &status, 0);
                if(WIFEXITED(status)){
                    snprintf(exitBuffer, sizeof(exitBuffer), "%d", WEXITSTATUS(status));
                    setVarVal("?", exitBuffer);
                    printf("%d\n", WEXITSTATUS(status));
                    if(cmds[i].separator != NULL){
                        if(strcmp(cmds[i].separator, "&&") == 0 && WEXITSTATUS(status) != 0 ||
                           strcmp(cmds[i].separator, "||") == 0 && WEXITSTATUS(status) == 0
                        )
                            i++;
                    }
                }
            }   
        }
    }
    for(int i = 0; assignments[i].name != NULL; i++){
        setVarVal(assignments[i].name, assignments[i].value);
    }
}

void parseTokens(char input[]){
    /* Examples:
     * cd /tmp && echo $PWD
     * lsblk && dmesg && echo Done
     * tar -xf tarball.tar.xz
*/
    // Typify the tokens
    uint32_t cmdCounter = 0;
    uint32_t argCounter = 0;
    uint32_t asnCounter = 0;
    const char delim[] = " ";
    for(int i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++){
        cmds[i].cmd = NULL;
        cmds[i].separator = NULL;
        for(int j = 0; j < sizeof(cmds[i].args) / sizeof(cmds[i].args[0]); j++)
            cmds[i].args[j] = NULL;
    }
    
    char *tok = strtok(input, " ");

    while(tok != NULL){
        if(strchr(tok, '=') != NULL){
            char *s = strchr(tok, '=');
            char *v = s + 1;
            char n[256];
            strncpy(n, tok, s - tok);
            assignments[asnCounter].value = strdup(v);
            assignments[asnCounter].name = strdup(n);
            tok = strtok(NULL, delim);
            continue;
        }

        cmds[cmdCounter].cmd=strdup(tok);
        while(tok != NULL){
            if(strcmp(tok, "&&") == 0){
                cmds[cmdCounter].separator = "&&"; 
                tok = strtok(NULL, delim);
                break;
            }
            else if(strcmp(tok, "||") == 0){
                cmds[cmdCounter].separator = "||";
                tok = strtok(NULL, delim);
                break;
            }
            cmds[cmdCounter].args[argCounter] = strdup(tok);
            tok = strtok(NULL, delim);
            argCounter++;
        }
        argCounter = 0;
        cmdCounter++;
        asnCounter++;
    }
}
