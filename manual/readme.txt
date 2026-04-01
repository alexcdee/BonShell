bonshell manual

This is a simple command line shell written in C
It supports basic interal commands and batch file executions

To compile the shell:
    make

How to run:
    ./bin/bonshell

How to run batch mode:
    ./bin/bonshell batchfile
(batch mode reads from the file until the end of the file is reached)

Interal Commands:

> cd 
Changes the current working directory
If no argument is provided, it displays the current directory

Example:
cd ..
cd Stage1

> clr
Clears the terminal screen
(It does not delete previous inputs/outputs, it moves the screen so it appears cleared)

Example:
clr

> dir 
Lists the contents of a directory using ls -al

Example:
dir
dir Stage1

> environ
Displayhs all the environment variables available to the shell

Example:
environ

> echo
Displayhs the given text back to the terminal

Example:
echo Hello World
echo We are at Stage1

> help
Displays this manual using a pager
Press space to scroll through the document.
Press q to quit

Example:
help

> pause
Pauses the shell and waits for the user to press Enter
(Only works in interactive mode, ignored in batch mode.)

Example:
pause


> quit
Exits the shell

Example:
quit


External Commands

Any command that is not in the interal command line is executed as an external program

The shell creates a child process using fork() and executes the program using execvp()

E.g.
    ls
    cat file.txt
    grep hello file.txt

Input and Output Redirection
The shell supports redirection of standard input and standard output.

Redirects output to a file
If the file exists it will be overwritten
E.g.
    echo hello > file.txt

Appends output to the end of a file
E.g.
    echo hello >> file.txt

Redirects input from a file
E.g.
    grep hello < file.txt

Internal commands that support output redirection
    dir
    environ
    echo
    help

Background Execution
If a command ends with the symbol &, it will run in the Background
The shell will immediately return to the prompt while the program continues running.
E.g.
    sleep 5 &

Environment Variables 
The shell sets the following environment variable:
shell
The full path of the simpleshell executable
E.g.
shell=/path/to/bin/bonshell

Child processes created by the shell receive the variable:
parent
The full path to the simpleshell executable that started them
    

Notes:
- The shell supports both interactive mode and batch mode
- In batch mode, commands are read from a file instead of standard input
- Prompts are only displayed in interactive mode

