#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 1024

extern char **environ;

void split_line(char *line, char **args);
char *resolve_path(char *cmd, char **env);
int handle_builtin(char **args, char **env, int last_status,
	int *should_exit, int *status_out);
int execute(char **args, char *name, int count, char **env, char *line);

#endif /* SHELL_H */
