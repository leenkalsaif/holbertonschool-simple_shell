#ifndef SHELL_H
#define SHELL_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

char *trim_line(char *line);
int execute(char *cmd, char *name, int count, char **env, char *line);

#endif /* SHELL_H */
