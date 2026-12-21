## holbertonschool-simple_shell
# Simple Shell (`hsh`)

A custom UNIX command-line interpreter written in C that replicates the core functionality of the Thompson shell (`/bin/sh`).

## Description

`hsh` reads commands from standard input (`stdin`) or a file, parses arguments, searches the `PATH` environment variable for executables, and executes them in child processes using system calls (`fork`, `execve`, `wait`). It supports both interactive and non-interactive modes.

## Requirements & Compilation

* **OS:** Ubuntu 20.04 LTS
* **Compiler:** `gcc` using `-Wall -Werror -Wextra -pedantic -std=gnu89`
* **Coding Style:** Betty style compliant

Compile all `.c` files with:
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
