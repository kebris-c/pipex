Pipex

Pipex is a project inspired by the Unix shell’s pipeline mechanism. It aims to reproduce the behavior of the following shell command:

< infile cmd1 | cmd2 > outfile

In other words, your program executes two commands in sequence, redirecting the input and output through pipes just like the shell does.

🧠 Objective

The goal is to understand how Unix processes, file descriptors, and pipes work at a low level. You will manipulate system calls such as fork(), pipe(), dup2(), and execve() to reproduce shell behavior.

⚙️ Usage Compilation

Compile the program with:

make ... make help # Show hel hint with others rules

This will generate the pipex executable.

Execution ./pipex infile "cmd1" "cmd2" outfile

Equivalent to:

< infile cmd1 | cmd2 > outfile

Example ./pipex input.txt "grep error" "wc -l" output.txt

This will execute:

< input.txt grep error | wc -l > output.txt

🧩 Mandatory Part

Handle two commands only.

Correctly manage input/output redirection and pipes.

Use only the following system calls:

open, close, read, write, malloc, free, perror, access, dup, dup2, execve, exit, fork, pipe, unlink, wait, waitpid

🔥 Bonus Part (if applicable)

If you implemented the bonus version, you should support:

Multiple commands (cmd1 | cmd2 | cmd3 | ... | cmdN)

Here_doc functionality:

./pipex here_doc LIMITER cmd1 cmd2 outfile

💡 Key Concepts

Pipes are used for inter-process communication.

Fork creates a child process to execute a command.

Dup2 redirects input/output to connect commands.

Execve replaces the current process with a new one.

Proper error handling is crucial to avoid leaks or zombie processes.

🧹 Cleaning make clean # Remove object files make fclean # Remove objects and executable make re # Recompile everything

🧑‍💻 Author Project developed for the 42 curriculum. By [Kebris-c].
