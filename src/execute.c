#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

#include "types.h"
#include "utils.h"

void executePipeline(Command *cmds, const uint32_t pipeCount);

void execute(const char* input){ 
    int status;
    char exitBuffer[3] = ""; 
    char errBuffer[256] = "";

    Command *cmds = getCommands();
    Assignment *assignments = getAssignments();

    if(input[0] == '\n' || input[0] == '\0')
        return;

    parseTokens(strdup(input));
    // mkdir -p test && cd test
    for(int i = 0; cmds[i].cmd != NULL; i++){
        if(cmds[i].separator != NULL && cmds[i].separator[0] == '|'){
            uint32_t pipeCount = 0;

            if(cmds[i+1].cmd == NULL){
                logErr("\033[1;33m[pipeline failure]\033[0m missing command after pipe\n");
                setVarVal("?", "2");
                break;
            }

            for(int j = i; cmds[j].separator != NULL && cmds[j].separator[0] == '|'; j++){
                pipeCount++;
            }
            i+=pipeCount;
            executePipeline(cmds, pipeCount);
            continue;
        }
        if(!runBuiltIn(cmds[i].cmd, cmds[i].args)){
            pid_t pid = fork();
            if ( pid == 0 ){
                execvp(cmds[i].cmd, cmds[i].args);
                if(errno == ENOENT){
                    snprintf(errBuffer, sizeof(errBuffer), "%s: command not found\n", cmds[i].cmd);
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
                        int exitStatus = strtol(getVarVal("?"), NULL, 10);
                        if(strcmp(cmds[i].separator, "&&") == 0 && exitStatus != 0 ||
                           strcmp(cmds[i].separator, "||") == 0 && exitStatus == 0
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

void executePipeline(Command *cmds, const uint32_t pipeCount){
    int **pipes;
    int status;
    char pipeExitBuffer[3];
    
    pid_t pids[pipeCount + 1];
    pipes = malloc(sizeof(*pipes) * pipeCount);
    for(int i = 0; i < pipeCount; i++){
        pipes[i] = malloc(sizeof(int) * 2);
        pipe(pipes[i]);
    }
    for(int i = 0; i <= pipeCount; i++){
        pids[i] = fork();
        if ( pids[i] == 0 ){
            if ( i > 0 ) dup2(pipes[i - 1][0], STDIN_FILENO);
            if ( i != pipeCount) dup2(pipes[i][1], STDOUT_FILENO);

            for(int j = 0; j < pipeCount; j++){
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            if (!runBuiltIn(cmds[i].cmd, cmds[i].args)){
                execvp(cmds[i].cmd, cmds[i].args);
                if(errno == ENOENT){
                    char errBuffer[256];
                    snprintf(errBuffer, sizeof(errBuffer), "\033[1;33m[pipe failure]\033[0m %s: command not found", cmds[i].cmd);
                    logErr(errBuffer);
                    exit(127);
                }
            }
        }
    }
    for(int i = 0; i < pipeCount; i++){
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    for(int i = 0; i <= pipeCount; i++){
        waitpid(pids[i], &status, 0);
        if(WIFEXITED(status)){
            snprintf(pipeExitBuffer, sizeof(pipeExitBuffer), "%d", WEXITSTATUS(status));
            setVarVal("?", pipeExitBuffer);
        }
    }
    free(pipes);
}
