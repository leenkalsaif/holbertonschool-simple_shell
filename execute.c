#include "shell.h"

/**
 * trim_line - removes spaces, tabs and newline around a command
 * @line: line read from input, modified in place
 *
 * Return: pointer to the first non-blank character
 */
char *trim_line(char *line)
{
	size_t len;

	line += strspn(line, " \t\n");
	len = strlen(line);
	while (len > 0 && strchr(" \t\n", line[len - 1]) != NULL)
		line[--len] = '\0';
	return (line);
}

/**
 * execute - runs a command in a child process and waits for it
 * @cmd: path of the program to run
 * @name: name of the shell
 * @count: current line number
 * @env: environment
 * @line: input buffer, freed by the child if execve fails
 *
 * Return: exit status of the command
 */
int execute(char *cmd, char *name, int count, char **env, char *line)
{
	pid_t pid;
	int status = 0, code;
	char *args[2];

	args[0] = cmd;
	args[1] = NULL;
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd, args, env);
		code = (errno == EACCES) ? 126 : 127;
		fprintf(stderr, "%s: %d: %s: %s\n", name, count, cmd,
			code == 126 ? "Permission denied" : "not found");
		free(line);
		_exit(code);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}
