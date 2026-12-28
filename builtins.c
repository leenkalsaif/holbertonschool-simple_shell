#include "shell.h"

/**
 * handle_builtin - checks and executes shell built-in commands
 * @args: NULL-terminated argument vector
 * @last_status: exit status of the previous command
 * @should_exit: set to 1 when exit is requested
 * @status_out: updated exit status for the built-in
 *
 * Return: 1 if handled as a built-in, 0 otherwise
 */
int handle_builtin(char **args, int last_status, int *should_exit,
	int *status_out)
{
	if (args == NULL || args[0] == NULL)
		return (0);
	if (strcmp(args[0], "exit") == 0)
	{
		*status_out = last_status;
		*should_exit = 1;
		return (1);
	}
	return (0);
}
