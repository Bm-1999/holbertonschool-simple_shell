#include "shell.h"

/**
 * print_not_found - Prints standard sh command-not-found error to stderr
 * @prog_name: Name of the shell executable (argv[0])
 * @count: Current command line count
 * @cmd: Command name that was not found
 */
void print_not_found(char *prog_name, int count, char *cmd)
{
	fprintf(stderr, "%s: %d: %s: not found\n", prog_name, count, cmd);
}

/**
 * execute_command - Resolves command path, forks if valid, and executes it
 * @args: NULL-terminated array of command and arguments
 * @line: Input buffer from getline (freed in child)
 * @prog_name: Name of the shell executable (argv[0])
 * @count: Command counter for error reporting
 *
 * Return: Exit status of the executed command, or 127 if not found
 */
int execute_command(char **args, char *line, char *prog_name, int count)
{
	pid_t pid;
	int status;
	char *cmd_path;

	cmd_path = find_command_path(args[0]);
	if (!cmd_path)
	{
		print_not_found(prog_name, count, args[0]);
		return (127);
	}

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		free(cmd_path);
		return (1);
	}
	if (pid == 0)
	{
		if (execve(cmd_path, args, environ) == -1)
		{
			perror(prog_name);
			free(cmd_path);
			free_args(args);
			free(line);
			exit(126);
		}
	}
	else
	{
		waitpid(pid, &status, 0);
		free(cmd_path);
		if (WIFEXITED(status))
			return (WEXITSTATUS(status));
	}
	return (0);
}
