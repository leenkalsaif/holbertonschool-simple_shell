# Simple Shell

A simple UNIX command interpreter written in C (Holberton School project).

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

Interactive mode:

    $ ./hsh
    ($) /bin/ls
    ($)

Press Ctrl+D to quit.

Non-interactive mode:

    $ echo "/bin/ls" | ./hsh

## Features (version 0.1)

- Displays a prompt and waits for a command
- Runs a program given by its path, with its arguments
- Prints an error if the program cannot be run
- Handles end of file (Ctrl+D)

PATH lookup and built-ins are not supported yet.

## Files

- shell.h: headers and prototypes
- main.c: main read loop
- execute.c: line trimming and program execution
- man_1_simple_shell: manual page
- AUTHORS: contributors

## Authors

- Leen Alsaif
- Mohammed Alabdulmohsen
