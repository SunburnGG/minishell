*This project has been created as part of the 42 curriculum by dkittaya.*

# Description

Minishell is a simplified Unix shell. The goal of this project is to recreate the core funtionalities of a shell, inspired by Bash.

It supports command execution, environment variable management, pipes, redirections, built-in commands, signals, exit statuses, and command parsing.

This project provides a deeper understanding of process creation, file descriptors, inter-process communication, and system calls in C.

# Team Organization

* **Parsing** - `dkittaya` 
	- Responsible for input parsing, tokenization, syntax analysis, quote handling, environment variable expansion, and preparing commands for execution.

* **Execution** - `dkittaya`
	- Responsible for command execution, process management, pipes, redirections, built-in commands, and signal handling during execution.

## Project Management

* **Team organization** 
	- Tasks were distributed since the start of the project and meetings organized atleast once a week.

* **Tools used for project management and communication**
	- GitHub
	- Discord

---

# Features

* Interactive command-line interface.

* Command execution using absolute and relative paths, as well as PATH lookup.

* Environment variable expansion `$VAR`.

* Exit status expansion `$?`.

* Single and double quote handling.

* Pipes `|` for inter-process communication.

* Input and output redirection :
	- `<` Input redirection.
	- `>` Output redirection.
	- `>>` Append redirection.
	- `<<` Here-document.

* Signal handling :
	- `Ctrl+C` Interruption signal.
	- `Ctrl+D` EOF signal.
	- `Ctrl+\` Quit signal.

* Command chaining and execution.

* Error handling and exit status management.

## Built-ins

| Command	| Description								|
| --------- | ----------------------------------------- | 
| echo		| Display text, with support for -n.		| 
| cd		| Change the current working directory.		| 
| pwd		| Display the current working directory.	| 
| export	| Set or update environment variables.		| 
| unset		| Remove environment variables.				| 
| env		| Display environment variables.			| 
| exit		| Exit the shell with a specified status.	| 

---

# Instructions

## Requirements

* Git
* GCC or Clang
* make
* Readline library

---

## Installation

* Clone project :

```
git clone git@github.com:SunburnGG/minishell.git
cd minishell
```

## Compile

* Compile the application :
```
make
```

* Clean .obj from compilation :
```
make clean
```

* Clean the application :
```
make fclean
```

* Recompile the application :
```
make re
```

## Usage

Run the application using :
```
./minishell
```

Once launched, you can enter commands just like in a regular Unix shell.

To exit:
```
exit
```

### Exemples

#### Basic commands

```
minishell > echo "Hello, World!"
Hello, World!

minishell > pwd
/home/user/minishell

minishell > cd ..
/home/user
```

#### Environment variables
```
minishell > export BLA=42
minishell > echo $BLA
42

minishell > echo $?
0
```

#### Pipes
```
minishell > ls -l | grep -wc minishell
1
```

#### Redirections
```
minishell > echo Hello > output.txt
minishell > cat < output.txt
Hello

minishell > echo World >> output.txt
minishell > cat output.txt
Hello
World
```

#### Here-document
```
minishell > cat << EOF
Hello World
EOF
Hello World
```

---

# Project Structure

```
.
├── Makefile
├── README.md
├── exec_explained.txt
├── include
│   ├── define.h
│   └── minishell.h
├── libft
│   ├── Makefile
│   ├── check_char.c
│   ├── ft_bzero.c
│   ├── ft_calloc.c
│   ├── ft_itoa.c
│   ├── ft_split.c
│   ├── ft_split_utils.c
│   ├── ft_strcmp.c
│   ├── ft_strdup.c
│   ├── ft_strlen.c
│   ├── ft_strncmp.c
│   └── libft.h
├── parse_explained
├── src
│   ├── exec
│   │   ├── exit_status.c
│   │   ├── ft_atoill.c
│   │   ├── ft_atoll.c
│   │   ├── ft_cd.c
│   │   ├── ft_cd_utils.c
│   │   ├── ft_echo.c
│   │   ├── ft_echo_utils.c
│   │   ├── ft_env.c
│   │   ├── ft_exec.c
│   │   ├── ft_exit.c
│   │   ├── ft_export.c
│   │   ├── ft_export_utils.c
│   │   ├── ft_export_utils2.c
│   │   ├── ft_heredoc.c
│   │   ├── ft_pipex.c
│   │   ├── ft_pipex_utils.c
│   │   ├── ft_pwd.c
│   │   ├── ft_redir.c
│   │   ├── ft_redirin.c
│   │   ├── ft_redirout.c
│   │   ├── ft_strjoin.c
│   │   ├── ft_unset.c
│   │   ├── my_env.c
│   │   ├── my_env_utils.c
│   │   ├── my_utils.c
│   │   ├── my_utils2.c
│   │   ├── my_utils3.c
│   │   ├── runcmd.c
│   │   └── signals.c
│   └── parsing
│       ├── build_cmd_table.c
│       ├── calculate_expand.c
│       ├── clean.c
│       ├── clean_utils.c
│       ├── cmd_table_utils.c
│       ├── create_args.c
│       ├── create_token.c
│       ├── error.c
│       ├── expand.c
│       ├── expand_utils.c
│       ├── expand_utils2.c
│       ├── main.c
│       ├── parsing.c
│       ├── quote.c
│       ├── redirection_list.c
│       ├── redirection_node.c
│       ├── redirections_token.c
│       ├── redirections_tokenization.c
│       ├── redirections_utils.c
│       ├── remove_quotes.c
│       ├── syntax_pipe_and_quote.c
│       ├── syntax_redirections.c
│       ├── token_node.c
│       ├── utils.c
│       └── variable_node.c
└── valgrind.supp
```

---

# Resources

* **Bash and POSIX**
	- https://pubs.opengroup.org/onlinepubs/9799919799/utilities/V3_chap02.html
	- https://www.gnu.org/software/bash/manual/bash.html
	- https://www.gnu.org/software/bash/manual/html_node/Bash-POSIX-Mode.html

* **Signals**
	- https://www.gnu.org/software/bash/manual/html_node/Signals.html

---

# AI Usage

AI tools were used as a learning and documentation aid, but not to automatically generate the final project code.

AI assistance was used for:

* Understanding Bash POSIX standards
* Clarifying technical shell behavior
* Debugging specific issues
* Generating examples for documentation and testing

All architectural decisions, implementation, debugging, and testing were performed manually by the project authors.

---

# Author

- Denis Kittayaso `dkittaya`

---

# License

This project was developed as part of the 42 School curriculum and is intended for educational purposes.
