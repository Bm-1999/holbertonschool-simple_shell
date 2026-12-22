#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

char **parse_line(char *line);
void free_args(char **args);
char *get_env_val(const char *name);
char *find_command_path(char *command);
void print_not_found(char *prog_name, int count, char *cmd);
int handle_builtin(char **args, char *line, int *last_status);
int execute_command(char **args, char *line, char *prog_name, int count);

#endif /* SHELL_H */
