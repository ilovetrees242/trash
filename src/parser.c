#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "utils.h"

char* parseInput(char *input){
    // cd $SRC/test && echo $SRC
    char newPrompt[512] = "";
    int counter = 0;
    int varNameCounter = 0;
    char varNameBuffer[256] = "";

    for(int i = 0; i < strlen(input); i++){
        if(input[i] == '$'){
            i++;
            while(input[i] != '/' && input[i] != '$' && input[i] != ' ' && input[i] != '|' && input[i] != '\\' && input[i] != '\0'){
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
        }
        newPrompt[counter] = input[i];
        counter++;
    }

    return strdup(newPrompt);
}
