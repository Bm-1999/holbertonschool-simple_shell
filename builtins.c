#include "shell.h"

/**
 * handle_builtin - Checks and executes built-in shell commands
 * @args: NULL-terminated array of command and arguments
 * @line: Raw input buffer from getline (freed before exiting)
 * @last_status: Exit status of the previously executed command
 *
 * Return: 1 if a built-in was executed, 0 otherwise
 */
int handle_builtin(char **args, char *line, int last_status)
{
	if (!args || !args[0])
		return (0);

	if (strcmp(args[0], "exit") == 0)
	{
		free_args(args);
		free(line);
		exit(last_status);
	}
	return (0);
}
