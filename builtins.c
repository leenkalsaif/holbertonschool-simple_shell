#include "shell.h"

/**
 * print_env - writes the current environment variables to standard output
 * @env: environment vector passed to main (may be NULL)
 *
 * Return: 0 on success, 1 on write failure
 */
static int print_env(char **env)
{
	char **target = (env != NULL) ? env : environ;
	size_t i = 0, len;

	if (target == NULL)
		return (0);
	while (target[i] != NULL)
	{
		len = strlen(target[i]);
		if (write(STDOUT_FILENO, target[i], len) < 0 ||
			write(STDOUT_FILENO, "\n", 1) < 0)
			return (1);
		i++;
	}
	return (0);
}

/**
 * handle_builtin - checks and executes shell built-in commands
 * @args: NULL-terminated argument vector
 * @env: environment vector
 * @last_status: exit status of the previous command
 * @should_exit: set to 1 when exit is requested
 * @status_out: updated exit status for the built-in
 *
 * Return: 1 if handled as a built-in, 0 otherwise
 */
int handle_builtin(char **args, char **env, int last_status,
	int *should_exit, int *status_out)
{
	if (args == NULL || args[0] == NULL)
		return (0);
	if (strcmp(args[0], "exit") == 0)
	{
		*status_out = last_status;
		*should_exit = 1;
		return (1);
	}
	if (strcmp(args[0], "env") == 0)
	{
		*status_out = print_env(env);
		return (1);
	}
	return (0);
}
