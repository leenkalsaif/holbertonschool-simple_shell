#include "shell.h"

/**
 * is_blank - checks for a space, tab or newline
 * @c: character to check
 *
 * Return: 1 if blank, 0 otherwise
 */
int is_blank(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

/**
 * trim_line - removes spaces, tabs and newline around a command
 * @line: line read from input, modified in place
 *
 * Return: pointer to the first non-blank character
 */
char *trim_line(char *line)
{
	int len = 0;

	while (is_blank(*line))
		line++;
	while (line[len] != '\0')
		len++;
	while (len > 0 && is_blank(line[len - 1]))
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
		code = (access(cmd, F_OK) == 0) ? 126 : 127;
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
