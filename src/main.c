#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <pwd.h>
#include <unistd.h>
#include <errno.h>
#include <readline/readline.h>
#include <readline/history.h>

#include "utils.h"

char *cmd;
char *args[128] = {};
char *tok = "";
char buffer[128] = "";
char *shellName = "";

extern char* user;

int main(int argc, char *argv[]){

    int         status;
    char        wd[256];
    char        prompt[384] = "";
    char        *input;
    bool        bRan;

    shellName = argv[0];
    
    initVariables();

    while ( true ) {
        getcwd(wd, 256);
        snprintf(prompt, sizeof(prompt), "[ %s | %s ]$ ", user, wd);

        bRan = false;
        input = readline(prompt);

        if ( input == NULL )
            break;
        else if ( input == "" || input[0] == '\n' )
            continue;
        else
            add_history(input);
            
        input = parseInput(strdup(input));

        execute(input);

        free(input);
        memset(prompt, '\0', sizeof(prompt));
    }
}
