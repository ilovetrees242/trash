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
#include <fcntl.h>

#include "utils.h"

char *cmd;
char *args[128] = {};
char *tok = "";
char buffer[128] = "";
char *shellName = "";

extern char* user;
extern char* hostname;

int main(int argc, char *argv[]){

    int     status;
    char    wd[256];
    char    prompt[384] = "";
    char    *input;
    bool    bRan;

    shellName = argv[0];
    
    initVariables();

    if(argv[1] != NULL){
        char line[256];
        FILE *script = fopen(argv[1], "r+");
        if(script == NULL){
            if(errno == ENOENT){
                logErr("\033[1;33m[script execution]\033[0m %s: %s\n", argv[1], strerror(errno));
                return 127;
            }
        }
        while(fgets(line, sizeof(line), script) != NULL){
            line[strlen(line) - 1] = '\0';
            execute(parseInput(line));
        }
        fclose(script);
        exit(0);
    }

    while ( true ) {
        getcwd(wd, sizeof(wd));
        snprintf(prompt, sizeof(prompt), "%s@%s %s $ ", user, hostname, parseInput(strdup(wd)));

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
