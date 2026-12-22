#include "shell.h"

/**
 * print_env - Prints all current environment variables to standard output
 */
void print_env(void)
{
	size_t i;

	if (!environ)
		return;

	for (i = 0; environ[i] != NULL; i++)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
	}
}

/**
 * handle_builtin - Checks and executes built-in shell commands
 * @args: NULL-terminated array of command and arguments
 * @line: Raw input buffer from getline (freed before exiting)
 * @last_status: Pointer to the exit status of the last executed command
 *
 * Return: 1 if a built-in was executed, 0 otherwise
 */
int handle_builtin(char **args, char *line, int *last_status)
{
	if (!args || !args[0])
		return (0);

	if (strcmp(args[0], "exit") == 0)
	{
		free_args(args);
		free(line);
		exit(*last_status);
	}
	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		*last_status = 0;
		return (1);
	}
	return (0);
}
