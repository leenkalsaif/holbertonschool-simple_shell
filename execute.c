#include "shell.h"

/**
 * split_line - splits a line into words
 * @line: line read from input, modified in place
 * @args: array filled with the words, ended by NULL
 *
 * Return: nothing
 */
void split_line(char *line, char **args)
{
	int i = 0;
	char *word = strtok(line, " \t\n");

	while (word != NULL && i < MAX_ARGS - 1)
	{
		args[i++] = word;
		word = strtok(NULL, " \t\n");
	}
	args[i] = NULL;
}

/**
 * execute - resolves PATH, runs a command in a child process, and waits
 * @args: program name or path followed by its arguments
 * @name: name of the shell
 * @count: current line number
 * @env: environment
 * @line: input buffer, freed by the child if execve fails
 *
 * Return: exit status of the command
 */
int execute(char **args, char *name, int count, char **env, char *line)
{
	char *cmd_path;
	pid_t pid;
	int status = 0, code;

	cmd_path = resolve_path(args[0], env);
	if (cmd_path == NULL)
	{
		if (strchr(args[0], '/') != NULL && access(args[0], F_OK) == 0)
		{
			fprintf(stderr, "%s: %d: %s: Permission denied\n",
				name, count, args[0]);
			return (126);
		}
		fprintf(stderr, "%s: %d: %s: not found\n",
			name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(cmd_path);
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd_path, args, env);
		code = (access(cmd_path, F_OK) == 0) ? 126 : 127;
		fprintf(stderr, "%s: %d: %s: %s\n", name, count, args[0],
			code == 126 ? "Permission denied" : "not found");
		free(cmd_path);
		free(line);
		_exit(code);
	}
	free(cmd_path);
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}
