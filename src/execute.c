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
                if(cmds[i].separator != NULL && cmds[i].separator[0] == '|'){
                    int totalPipes = 0;
                    int **pipes;
                    for(int j = i; cmds[j].separator != NULL; j++){
                        if(cmds[j].separator[0] == '|') totalPipes++;
                    }
                    pipes = malloc(sizeof(int) * (size_t) totalPipes);
                    for(int j = 0; j < sizeof(pipes) / sizeof(pipes[0]); j++){
                        pipes[i] = malloc(sizeof(int) * 2);
                        pipe(pipes[i]);
                    }
                    
                    for(int j = i; cmds[j].cmd != NULL; j++){
                        if ( cmds[j].separator[0] != '|' ) break;
                        if ( j != i ) dup2(pipes[0][0], STDIN_FILENO ) 
                        if ( cmds[j+1].separator != NULL ) dup2(pipes[0][1], STDOUT_FILENO)

                        for(int k = 0; k < totalPipes; k++){
                            close(pipes[k][0]);
                            close(pipes[k][1]);
                        }
                    }

                    for(int j = 0; j < sizeof(pipes) / sizeof(pipes[0]); j++){
                        free(pipes[i]);
                    }
                    free(pipes);
                }
                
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
                    }
                }
            }   
        }
    }
    for(int i = 0; assignments[i].name != NULL; i++){
        setVarVal(assignments[i].name, assignments[i].value);
    }
}
