#include "shell.h"

/**
 * main - entry point of the simple shell
 * @argc: number of arguments (unused)
 * @argv: argument vector, argv[0] is used in error messages
 * @env: environment passed to executed programs
 *
 * Return: exit status of the last command
 */
int main(int argc, char **argv, char **env)
{
	char *line = NULL, *args[MAX_ARGS];
	size_t size = 0;
	int count = 0, status = 0, should_exit = 0;

	(void)argc;
	while (!should_exit)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		if (getline(&line, &size, stdin) == -1)
			break;
		count++;
		split_line(line, args);
		if (args[0] != NULL)
		{
			if (handle_builtin(args, env, status, &should_exit, &status) == 0)
				status = execute(args, argv[0], count, env, line);
		}
	}
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);
	free(line);
	return (status);
}
