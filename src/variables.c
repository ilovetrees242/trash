#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"

#define MAXVARS 65536

Var Variables[MAXVARS] = { NULL };

int hash(int key){
    return key % MAXVARS;
}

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
    if(getenv(varName) != NULL)
        return getenv(varName);

    for(int i = 0; i < sizeof(Variables) / sizeof(Var); i++){
        if(Variables[i].name != NULL){
            if(strcmp(Variables[i].name, varName) == 0){
                return Variables[i].value;
            }
        }
    }
    return NULL;
}
int setVarVal(const char* varName, const char* varVal){
    int index = getVarNameIndex(varName);

    if(index == -1)
        index = getUnoccupiedIndex();

    if(index != -1){
        Variables[index].name = strdup(varName);
        Variables[index].value = strdup(varVal);
        return 0;
    }
    else
        return 1;
}
int unsetVar(const char* varName){
    int index = getVarNameIndex(varName);

    if(index == -1)
        return 1;

    if(index != -1){
        Variables[index].name = NULL;
        Variables[index].value = NULL;
        return 0;
    }
}
