#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

#include "types.h"
#include "utils.h"

void execute(const char* input){ 
    int status;
    char exitBuffer[4] = ""; 
    char errBuffer[256] = "";

    Command *cmds = getCommands();
    Assignment *assignments = getAssignments();

   
    if(input[0] == '\n' || input[0] == '\0')
        return;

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
                    if(cmds[i].separator != NULL){
                        if(strcmp(cmds[i].separator, "&&") == 0 && WEXITSTATUS(status) != 0 ||
                           strcmp(cmds[i].separator, "||") == 0 && WEXITSTATUS(status) == 0
                        )
                            i++;
                        else if(strcmp(cmds[i].separator, "|") == 0){
                            int pipes = 0;
                            for(int i = 0; i < sizeof(cmds[0]) / sizeof(cmds[0].separator); i++){
                                if(strcmp(cmds[i].separator, "|") == 0){
                                    pipes++;
                                }
                            }
                            
                        }
                    }
                }
            }   
        }
    }
    for(int i = 0; assignments[i].name != NULL; i++){
        setVarVal(assignments[i].name, assignments[i].value);
    }
}
