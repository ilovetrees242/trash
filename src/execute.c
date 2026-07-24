#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

#include "types.h"
#include "utils.h"

typedef struct Command {
    char* cmd;
    char *args[32];
    bool builtin;
} Command;

Command cmds[256];
Token toks[256];

void parseTokens(const char input[]);

void execute(const char* input){ 
    int status;
    int cmdCounter = 0;
    char buffer[3]; 
    char errbuffer[256];

    parseTokens(input);
    // mkdir -p test && test
    for(int i = 0; i < sizeof(toks) / sizeof(toks[0]); i++){
        if(toks[i].type == NULL || toks[i].value == NULL)
            break;

        if(strcmp(toks[i].type, "CMD") == 0){
            pid_t pid = fork();
            if ( pid == 0 ){
                execvp(cmds[cmdCounter].cmd, cmds[cmdCounter].args);
                if(errno == 2){
                    snprintf(errbuffer, sizeof(errbuffer), "%s: command not found", cmds[cmdCounter].cmd);
                    logErr(errbuffer);
                    exit(127);
                }
            }
            else {
                waitpid(pid, &status, 0);
                if(WIFEXITED(status)){
                    snprintf(buffer, sizeof(buffer), "%d", WEXITSTATUS(status));
                    setVarVal("?", buffer);
                }
            }
            for(int j = 0; j < sizeof(cmds[cmdCounter].args) / sizeof(cmds[cmdCounter].args[0]); j++){
                if(cmds[cmdCounter].args[j] == NULL)
                    break;

                i++;
            }
            cmdCounter++;
        }
        else if(strcmp(toks[i].type, "SEP") == 0)
            continue;
        else if(strcmp(toks[i].type, "BI") == 0){
            runBuiltIn(cmds[cmdCounter].cmd, cmds[cmdCounter].args);
            cmdCounter++;
        }
        else if(strcmp(toks[i].type, "ASIGN") == 0){
            char *s = strchr(toks[i].value, '=');
            char *v = s + 1;
            char n[256];

            if(toks[i].value[0] != '='){
                strncpy(n, toks[i].value, s - toks[i].value);
                setVarVal(n, v);
            }

        }
    }
}

void parseTokens(const char input[]){
    /* Examples:
     * cd /tmp && echo $PWD
     * lsblk && dmesg && echo Done
     * tar -xf tarball.tar.xz
*/
    int counter = 0;
    int argCounter = 0;
    int cmdCounter = 0;
    const char delim[] = " ";
    char *parseBuffer = strdup(input);
    char *tok;

    // Typify the tokens
    for(int i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++){
        cmds[i].cmd = NULL;
        for(int j = 0; j < sizeof(cmds[i].args) / sizeof(cmds[i].args[0]); j++)
            cmds[i].args[j] = NULL;
        cmds[i].builtin = false;
        toks[i].value = NULL;
        toks[i].type = NULL;
    }
    tok = strtok(parseBuffer, delim);
    while(tok != NULL){
        if(tok != NULL && strcmp(tok, "&&") == 0 || strcmp(tok, "||") == 0){
            toks[counter].type = "SEP";
            toks[counter].value = strdup(tok);
            counter++;
            tok = strtok(NULL, delim);
        }

        if(checkIfBuiltIn(tok))
            toks[counter].type = "BI";
		else if(strchr(tok, '=') != NULL){
            toks[counter].type = "ASIGN";
            toks[counter].value = strdup(tok);
		}
        else
		    toks[counter].type = "CMD";
	    	
        toks[counter].value = tok;
        counter++;
        tok = strtok(NULL, delim);
        while(tok != NULL){
            if(strcmp(tok, "&&") == 0 || strcmp(tok, "||") == 0)
                break;
            toks[counter].value = strdup(tok);
            toks[counter].type = "ARG";
            counter++;
            tok = strtok(NULL, delim);
        }
    }

    for(int i = 0; i < sizeof(toks) / sizeof(toks[0]); i++){
        if(toks[i].value == NULL || toks[i].type == NULL)
            break;

        if(strcmp(toks[i].type, "BI") == 0)
            cmds[cmdCounter].builtin = true;
        else
            cmds[cmdCounter].builtin = false;

        if(strcmp(toks[i].type, "CMD") == 0 || strcmp(toks[i].type, "BI") == 0){
            cmds[cmdCounter].cmd = toks[i].value;
            cmds[cmdCounter].args[argCounter] = toks[i].value;
            i++;
            argCounter++;
            while(toks[i].type != NULL && strcmp(toks[i].type, "SEP") != 0){
                cmds[cmdCounter].args[argCounter] = toks[i].value;
                i++;
                argCounter++;
            }
            argCounter = 0;
            cmdCounter++;
        }
        else if(strcmp(toks[i].type, "SEP") == 0 || strcmp(toks[i].type, "ASIGN") == 0)
            continue;
    }
}
