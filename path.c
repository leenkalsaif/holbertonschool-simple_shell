#include "shell.h"

/**
 * get_path_env - finds the PATH value inside env
 * @env: environment array
 *
 * Return: pointer to PATH value, or NULL if not found
 */
static char *get_path_env(char **env)
{
	size_t i = 0;

	if (env == NULL)
		return (NULL);
	while (env[i] != NULL)
	{
		if (strncmp(env[i], "PATH=", 5) == 0)
			return (env[i] + 5);
		i++;
	}
	return (NULL);
}

/**
 * build_full_path - joins directory and command with '/'
 * @dir: directory path
 * @cmd: command name
 *
 * Return: newly allocated path string, or NULL on failure
 */
static char *build_full_path(const char *dir, const char *cmd)
{
	size_t dlen = strlen(dir), clen = strlen(cmd);
	char *full = malloc(dlen + clen + 2);

	if (full == NULL)
		return (NULL);
	memcpy(full, dir, dlen);
	full[dlen] = '/';
	memcpy(full + dlen + 1, cmd, clen + 1);
	return (full);
}

/**
 * dup_string - duplicates a string using malloc (C89 safe)
 * @src: source string
 *
 * Return: newly allocated copy, or NULL on failure
 */
static char *dup_string(const char *src)
{
	size_t len = strlen(src);
	char *copy = malloc(len + 1);

	if (copy == NULL)
		return (NULL);
	memcpy(copy, src, len + 1);
	return (copy);
}

/**
 * resolve_path - resolves a command using direct path or PATH
 * @cmd: command name or path
 * @env: environment array
 *
 * Return: allocated executable path if found, or NULL otherwise
 */
char *resolve_path(char *cmd, char **env)
{
	char *path_val, *path_copy, *dir, *candidate;
	struct stat st;

	if (cmd == NULL || *cmd == '\0')
		return (NULL);
	if (strchr(cmd, '/') != NULL)
	{
		if (stat(cmd, &st) == 0 && (st.st_mode & S_IFMT) != S_IFDIR)
			return (dup_string(cmd));
		return (NULL);
	}
	path_val = get_path_env(env);
	if (path_val == NULL || *path_val == '\0')
		return (NULL);
	path_copy = dup_string(path_val);
	if (path_copy == NULL)
		return (NULL);
	dir = strtok(path_copy, ":");
	while (dir != NULL)
	{
		candidate = build_full_path((*dir == '\0') ? "." : dir, cmd);
		if (candidate != NULL && stat(candidate, &st) == 0 &&
			(st.st_mode & S_IFMT) != S_IFDIR && access(candidate, X_OK) == 0)
		{
			free(path_copy);
			return (candidate);
		}
		free(candidate);
		dir = strtok(NULL, ":");
	}
	free(path_copy);
	return (NULL);
}
