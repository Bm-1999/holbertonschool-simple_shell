#include "shell.h"

/**
 * trim_newline - Removes trailing newline and spaces from input
 * @str: Input string to clean
 *
 * Return: Pointer to the cleaned string
 */
char *trim_newline(char *str)
{
	size_t len;

	if (!str)
		return (NULL);

	len = strlen(str);
	while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == ' ' ||
			   str[len - 1] == '\t'))
	{
		str[len - 1] = '\0';
		len--;
	}
	while (*str == ' ' || *str == '\t')
		str++;

	return (str);
}

/**
 * main - Entry point for Simple Shell 0.1
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Always 0 (Success)
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd = NULL;
	size_t len = 0;
	ssize_t nread;
	int interactive = isatty(STDIN_FILENO);

	(void)argc;
	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		cmd = trim_newline(line);
		if (cmd[0] != '\0')
			execute_command(cmd, argv[0]);
	}
	free(line);
	return (0);
}

