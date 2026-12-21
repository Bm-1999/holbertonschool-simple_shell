#include "shell.h"

/**
 * execute_command - Forks a child process and executes a single-word command
 * @cmd: Command path to execute
 * @prog_name: Name of the shell executable (argv[0]) for error messages
 */
void execute_command(char *cmd, char *prog_name)
{
	pid_t pid;
	int status;
	char *args[2];

	args[0] = cmd;
	args[1] = NULL;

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
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		wait(&status);
	}
}

