#include "shell.h"

/**
 * parse_line - Splits an input line into an array of tokens (arguments)
 * @line: Raw input string from getline
 *
 * Return: NULL-terminated array of argument strings, or NULL if empty/failed
 */
char **parse_line(char *line)
{
	char **args = NULL;
	char *token;
	size_t bufsize = 64, i = 0;

	args = malloc(sizeof(char *) * bufsize);
	if (!args)
		return (NULL);

	token = strtok(line, " \t\r\n");
	while (token != NULL)
	{
		args[i++] = token;
		if (i >= bufsize)
		{
			bufsize += 64;
			args = realloc(args, sizeof(char *) * bufsize);
			if (!args)
				return (NULL);
		}
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;

	if (i == 0)
	{
		free(args);
		return (NULL);
	}
	return (args);
}

/**
 * free_args - Frees the argument array allocated by parse_line
 * @args: NULL-terminated array of strings
 */
void free_args(char **args)
{
	if (args)
		free(args);
}
