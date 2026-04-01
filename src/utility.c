#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>
#include "bonshell.h"

extern char **environ; // access to environment variables

#include <fcntl.h>


// internal commands //
// change directory
void run_cd(char *arg) {
   if (arg == NULL) {
        // no argument -> print current directory
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        printf("%s\n", cwd);
    } else {
        // attempt to change directory
        if (chdir(arg) != 0) {
            perror("cd"); // print error if path invalid
        }
    }
}
// clear screen
void run_clr(void) {
    system("clear");
}

// list directory contents
void run_dir(char *arg) {
    char command[2048];

    if (arg == NULL) {
        // no directory given -> list current directory
        snprintf(command, sizeof(command), "ls -al");
    } else {
        // list the given directory
        snprintf(command, sizeof(command), "ls -al %s", arg);
    }

    system(command);
}

// print environment variables
void run_environ(void) {
    for (char **env = environ; *env != NULL; env++) { // looking for every string (env var) until NULL
        printf("%s\n", *env);
    }
}

// echo command -> print args
void run_echo(char *args[], char *output_file, int append) {
    int saved_stdout = -1;

    // apply redirection if needed
    if (output_file != NULL) {
        FILE *f;

        if (append)
            f = fopen(output_file, "a");
        else
            f = fopen(output_file, "w");

        if (f == NULL) {
            perror("output redirection");
            return;
        }

        saved_stdout = dup(STDOUT_FILENO); // save original stdout
        dup2(fileno(f), STDOUT_FILENO);
        fclose(f);
    }

    // echo in shell
    for (int i = 1; args[i] != NULL; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");

    // restore stdout if it was redirected
    if (saved_stdout != -1) {
        fflush(stdout);
        dup2(saved_stdout, STDOUT_FILENO);
        close(saved_stdout);
    }
}


// pause shell until enter is pressed
void run_pause(void) {
    printf("Press Enter to continue...");
    fflush(stdout);
    while (getchar() != '\n') { }
}
// display help file
void run_help(void) {
    system("more manual/readme.txt"); // more allows pager program
}

// quit shell
void run_quit(void){
    exit(0);
}


// external command //
void run_external(char *args[], int background, char *input_file, char *output_file, int append) {
    pid_t pid = fork(); // create child process

    if (pid == 0) {

        // input redirection | <
        if (input_file != NULL) {
            int fd = open(input_file, O_RDONLY);
            if (fd < 0) {
                perror("input redirection");
                exit(1);
            }
            dup2(fd, STDIN_FILENO); // replace stdin with file
            close(fd);
        }

        // output redirection |  > / >>
        if (output_file != NULL) {
            FILE *f;

            if (append)
                f = fopen(output_file, "a");   // append to end >>
            else
                f = fopen(output_file, "w");   // overwrite >

            if (f == NULL) {
                perror("output redirection");
                exit(1);
            }

            dup2(fileno(f), STDOUT_FILENO); // redirect stdout to file
            fclose(f);
        }

        // exec
        if (execvp(args[0], args) == -1) {
            perror("execvp"); // error if command not found
        }

        exit(EXIT_FAILURE); // makes sure child exits if exec fails
    }

    else if (pid > 0) {
        if (background) {
            // background process -> do not wait
            printf("[PID %d running in background]\n", pid);
        } else {
            while (wait(NULL) > 0); // clean up all finished child processes
        }
    }
}
