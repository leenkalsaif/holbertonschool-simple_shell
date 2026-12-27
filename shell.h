#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 1024

void split_line(char *line, char **args);
int execute(char **args, char *name, int count, char **env, char *line);

#endif /* SHELL_H */
