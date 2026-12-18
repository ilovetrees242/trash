#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "utils.h"
#include "types.h"

Command cmds[256];
Assignment assignments[256];

char* parseInput(const char *input){
    // Non quoted example : cd ~/Downloads/$SRC/test && echo $SRC
    // Single quoted example : echo '$150'
    // Double quoted echo "Steinway & Sons"
    char newPrompt[512] = "";
    int counter = 0;
    int varNameCounter = 0;
    char varNameBuffer[256] = "";

    for(int i = 0; i < strlen(input); i++){
        switch(input[i]){
            case '$':
                i++;
                while(input[i] != '&' && input[i] != '/' && input[i] != '$' && input[i] != ' ' && input[i] != '|' && input[i] != '\\' && input[i] != '\0'){
                    varNameBuffer[varNameCounter] = input[i];
                    varNameCounter++;
                    i++;
                }
                varNameCounter = 0;
                if(getVarVal(varNameBuffer) != NULL){
                    strcat(newPrompt, getVarVal(varNameBuffer));
                    counter+=strlen(getVarVal(varNameBuffer));
                }
                strcpy(varNameBuffer, "");
                break;
            case '~':
                strcat(newPrompt, homedir);
                counter+=homedir_length;
                i++;
        }
        newPrompt[counter] = input[i];
        counter++;
    }

    return strdup(newPrompt);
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

    char *tok = strtok(input, " ");

    for(int i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++){
        cmds[i].cmd = NULL;
        cmds[i].separator = NULL;
        for(int j = 0; j < sizeof(cmds[i].args) / sizeof(cmds[i].args[0]); j++){
            cmds[i].args[j] = NULL;
        }
    }
    for(int i = 0; i < sizeof(assignments) / sizeof(assignments[0]); i++){
        assignments[i].name = NULL;
        assignments[i].value = NULL;
    }

    while(tok != NULL){
        if(strchr(tok, '=') != NULL){
            char *s = strchr(tok, '=');
            char *v = s + 1;
            char *n = (char*) malloc((s - tok));
            n[s - tok] = '\0';
            strncpy(n, tok, s - tok);
            assignments[asnCounter].value = strdup(v);
            assignments[asnCounter].name = strdup(n);
            free(n);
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
            else if(tok[0] == '|'){
                cmds[cmdCounter].separator = "|";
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

Command* getCommands(){
    return cmds;
}
Assignment* getAssignments(){
    return assignments;
}
