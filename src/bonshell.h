#ifndef BONSHELL_H
#define BONSHELL_H

#define MAX_ARGS 64

// internal commands
void run_cd(char *arg);
void run_clr(void);
void run_dir(char *arg);
void run_environ(void);
void run_echo(char *args[], char *output_file, int append);
void run_pause(void);
void run_help(void);
void run_quit(void);

// external command
void run_external(char *args[], int background, char *input_file, char *output_file, int append);


#endif