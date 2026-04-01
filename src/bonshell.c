#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "bonshell.h"

int main(void) {

    char input[1024]; // stores user input
    char *args[MAX_ARGS]; // token command args

    while (1) {

        // display prompt
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        printf("%s> ", cwd);
        fflush(stdout); // ensures prompt is printed immediately

        // read input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        // remove trailing newline
        input[strcspn(input, "\n")] = 0;

        // parse input into args
        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            i++;
            args[i] = strtok(NULL, " ");
        }

        if (args[0] == NULL) continue; // ignore empty input

        // redirection <, > & >>
        char *input_file = NULL;
        char *output_file = NULL;
        int append = 0;

        for (int j = 0; args[j] != NULL; j++) {

            if (strcmp(args[j], "<") == 0) {
                if (args[j + 1] == NULL) {
                    fprintf(stderr, "syntax error: expected filename after '<'\n");
                    args[j] = NULL;
                    break;
                }
                input_file = args[j + 1]; // file for input
                args[j] = NULL;           // remove operator from args
                args[j + 1] = NULL;       // remove filename from args
                j++;
            }
            else if (strcmp(args[j], ">>") == 0) {
                if (args[j + 1] == NULL) {
                    fprintf(stderr, "syntax error: expected filename after '>>'\n");
                    args[j] = NULL;
                    break;
                }
                output_file = args[j + 1]; // append output file
                append = 1;
                args[j] = NULL;
                args[j + 1] = NULL;
                j++;
            }
            else if (strcmp(args[j], ">") == 0) {
                if (args[j + 1] == NULL) {
                    fprintf(stderr, "syntax error: expected filename after '>'\n");
                    args[j] = NULL;
                    break;
                }
                output_file = args[j + 1]; // overwrite output file
                append = 0;
                args[j] = NULL;
                args[j + 1] = NULL;
                j++;
            }
        }

        // check background execution &
        int background = 0;
        for (int j = 0; args[j] != NULL; j++) {
            if (strcmp(args[j], "&") == 0) {
                background = 1; // run in background
                args[j] = NULL; // remove & from args
                break;
            }
        }

        // internal command check

        if (strcmp(args[0], "cd") == 0) {
           run_cd(args[1]);
        }
        else if (strcmp(args[0], "clr") == 0) {
           run_clr();
        }
        else if (strcmp(args[0], "dir") == 0) {
            run_dir(args[1]);
        }
        else if (strcmp(args[0], "environ") == 0) {
            run_environ();
        }
        else if (strcmp(args[0], "echo") == 0) {
           run_echo(args, output_file, append);
        }
        else if (strcmp(args[0], "pause") == 0) {
            run_pause();
        }
        else if (strcmp(args[0], "help") == 0) {
            run_help();
        }
        else if (strcmp(args[0], "quit") == 0) {
            run_quit();
        }

        // else run external comands
        // executed using fork() + execvp() in utility.c
        else {
            run_external(args, background, input_file, output_file, append);
        }
    }

    return 0;
}