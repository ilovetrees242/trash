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

int main(){

    int         status;
    struct      passwd *pw = getpwuid(geteuid());
    char        wd[256];
    char        prompt[384] = "";
    char        *input;
    const char* user = pw->pw_name;
    const char* homedir = pw->pw_dir;
    bool        bRan;
    
    while ( true ) {
        getcwd(wd, 256);
        if (strstr(wd, homedir) != NULL){
            char buffer[256];
            wd[0] = '~';
            strncpy(buffer, wd + strlen(homedir), strlen(wd));
            for(int i = 1; i < 256 - 1; i++){
                wd[i] = '\0';
            }
            strcat(wd, buffer);
        }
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
