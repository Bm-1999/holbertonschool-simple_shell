#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

char **parse_line(char *line);
void free_args(char **args);
void execute_command(char **args, char *line, char *prog_name);

#endif /* SHELL_H */
