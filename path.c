#include "shell.h"

/**
 * get_env_val - Retrieves the value of an environment variable from environ
 * @name: Name of the environment variable (e.g., "PATH")
 *
 * Return: Pointer to the value string inside environ, or NULL if not found
 */
char *get_env_val(const char *name)
{
	size_t len, i;

	if (!name || !environ)
		return (NULL);

	len = strlen(name);
	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * build_full_path - Concatenates a directory path and command name
 * @dir: Directory string
 * @command: Command string
 *
 * Return: Newly allocated "dir/command" string, or NULL on failure
 */
char *build_full_path(char *dir, char *command)
{
	char *full_path;
	size_t dir_len = strlen(dir), cmd_len = strlen(command);

	full_path = malloc(dir_len + cmd_len + 2);
	if (!full_path)
		return (NULL);

	strcpy(full_path, dir);
	full_path[dir_len] = '/';
	strcpy(full_path + dir_len + 1, command);
	return (full_path);
}

/**
 * find_command_path - Resolves a command to an executable path via PATH
 * @command: Command typed by the user
 *
 * Return: Allocated full path if found, or NULL if command does not exist
 */
char *find_command_path(char *command)
{
	char *path_env, *path_copy, *dir, *full_path;
	struct stat st;

	if (!command || command[0] == '\0')
		return (NULL);

	if (strchr(command, '/') != NULL)
	{
		if (stat(command, &st) == 0 && !S_ISDIR(st.st_mode) &&
		    access(command, X_OK) == 0)
			return (strdup(command));
		return (NULL);
	}

	path_env = get_env_val("PATH");
	if (!path_env || path_env[0] == '\0')
		return (NULL);

	path_copy = strdup(path_env);
	if (!path_copy)
		return (NULL);

	dir = strtok(path_copy, ":");
	while (dir != NULL)
	{
		full_path = build_full_path(dir, command);
		if (full_path && stat(full_path, &st) == 0 &&
		    !S_ISDIR(st.st_mode) && access(full_path, X_OK) == 0)
		{
			free(path_copy);
			return (full_path);
		}
		free(full_path);
		dir = strtok(NULL, ":");
	}
	free(path_copy);
	return (NULL);
}
