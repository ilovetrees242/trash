#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "utils.h"

char* parseInput(char *input){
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
                strcat(newPrompt, "/home/riy");
                counter+=homedir_length;
                i++;
        }
        newPrompt[counter] = input[i];
        counter++;
    }

    return strdup(newPrompt);
}
