#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int is_blank(char c);
char *trim_line(char *line);
int execute(char *cmd, char *name, int count, char **env, char *line);

#endif /* SHELL_H */

