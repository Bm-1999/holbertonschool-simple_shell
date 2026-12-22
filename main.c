#include "shell.h"

/**
 * main - Entry point for Simple Shell 0.4
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Exit status of the last executed command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args = NULL;
	size_t len = 0;
	ssize_t nread;
	int interactive = isatty(STDIN_FILENO);
	int count = 0, last_status = 0;

	(void)argc;
	while (1)
	{
		count++;
		if (interactive)
			write(STDOUT_FILENO, ":) ", 3);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		args = parse_line(line);
		if (args != NULL)
		{
			if (!handle_builtin(args, line, last_status))
				last_status = execute_command(args, line, argv[0], count);
			free_args(args);
		}
	}
	free(line);
	return (last_status);
}
