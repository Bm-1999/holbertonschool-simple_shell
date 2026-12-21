#include "shell.h"

/**
 * execute_command - Forks a child process and executes a command with args
 * @args: NULL-terminated array of command and arguments
 * @line: Input buffer from getline (freed in child on failure)
 * @prog_name: Name of the shell executable (argv[0]) for error messages
 */
void execute_command(char **args, char *line, char *prog_name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return;
	}
	if (pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
		{
			perror(prog_name);
			free_args(args);
			free(line);
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		wait(&status);
	}
}
