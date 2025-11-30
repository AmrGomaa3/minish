# minish

A lightweight Unix shell implementation written in C from the ground up, with no reliance on standard library memory management (malloc/free) or string utilities.

---
Video demo: https://youtu.be/7xRfWpndK-k
--

## Demo

![Sample Run](./assets/minish_demo.gif)

## Features

- **Command Execution** - Execute programs with argument parsing
- **Pipe Support** - Chain commands with the pipe operator (`|`)
- **Background Jobs** - Run commands in the background with `&` and automatic zombie process reaping
- **Built-in Commands** - `cd` and `exit`
- **Quote Handling** - Single and double quote support for argument grouping
- **Escape Sequences** - Backslash escape character support
- **Memory Management** - Manual memory allocation using `sbrk()` and `brk()` system calls

## Examples

Execute a command:
```
:$ ls -la
```

Run a command in the background:
```
:$ sleep 100 &
Background job started
:$ 
Background job done
```

Pipe commands together:
```
:$ echo hello | tr a-z A-Z
HELLO
```

Change directories:
```
:$ cd src
```

Exit the shell:
```
:$ exit
```

## Implementation Details

### No Standard Library

This shell is built entirely from scratch without using standard library functions for:
- Memory allocation (`malloc`, `free`)
- String operations (`strlen`, `strcmp`, `strcpy`)
- Input/output (`printf`, `scanf`, `gets`)

Instead, all functionality is implemented using:
- `sbrk()` and `brk()` for memory management
- `read()` and `write()` for I/O
- Custom string utilities in `util.c`
- Direct system calls for process management

### Architecture

- **minish.c** - Main event loop handling command execution, pipes, and background jobs
- **parser.c** - Tokenization and parsing of shell commands
- **io.c** - Input/output handling and prompt reader
- **builtins.c** - Built-in shell commands (`cd`)
- **util.c** - Custom string manipulation utilities
- **Makefile** - Build configuration

### Process Management

Commands are executed via `fork()` and `execvp()`. Pipe support creates two child processes connected via a file descriptor pair. Background jobs are tracked with `waitpid()` using the `WNOHANG` flag to reap zombies without blocking the shell.

## Limitations

- Single pipe per command (no command chaining with multiple pipes)
- No input/output redirection (`>`, `<`, `>>`, `<<`)
- No job control features beyond background execution

## License

The project is licensed under the MIT License.
See the [LICENSE](./LICENSE) file for license information.

## Author

**Amr Gomaa**  
Self-taught systems/software developer with a background in engineering.  
GitHub: [AmrGomaa3](https://github.com/AmrGomaa3)

