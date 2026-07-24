#include <stdio.h>
#include <string.h>

#include "types.h"

Var Variables[256] = { NULL };

int getUnoccupiedIndex(){
    for(int i = 0; i < sizeof(Variables) / sizeof(Var); i++){
        if(Variables[i].name == NULL && Variables[i].value == NULL){
            return i;
        }   
    }
    return -1;
}
int getVarNameIndex(const char* varName){
    for(int i = 0; i < sizeof(Variables) / sizeof(Var); i++){
        if(Variables[i].name != NULL && strcmp(Variables[i].name, varName) == 0)
            return i;
    }
    return -1;
}

char* getVarVal(const char* varName){
    for(int i = 0; i < sizeof(Variables) / sizeof(Var); i++){
        if(Variables[i].name != NULL){
            if(strcmp(Variables[i].name, varName) == 0){
                return Variables[i].value;
            }
        }
    }
    return NULL;
}
void setVarVal(const char* varName, const char* varVal){
    int index = getVarNameIndex(varName);

    if(index == -1)
        index = getUnoccupiedIndex();

    if(index != -1){
        Variables[index].name = strdup(varName);
        Variables[index].value = strdup(varVal);
    }
}
