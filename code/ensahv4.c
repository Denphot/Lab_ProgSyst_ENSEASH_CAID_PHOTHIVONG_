#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define DEFAULT_PROMPT "enseash % "

void display_message(const char *msg) {
    write(STDOUT_FILENO, msg, strnlen(msg, BUFFER_SIZE));
}

void display_prompt(int has_previous_cmd, int status) {
    char prompt_buf[PROMPT_SIZE];
    int len = 0;

    if (!has_previous_cmd) {
        display_message(DEFAULT_PROMPT);
        return;
    }

    if (WIFEXITED(status)) {
        len = snprintf(prompt_buf, PROMPT_SIZE, "enseash [exit:%d] %% ", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        len = snprintf(prompt_buf, PROMPT_SIZE, "enseash [sign:%d] %% ", WTERMSIG(status));
    }

    if (len > 0) {
        write(STDOUT_FILENO, prompt_buf, (size_t)len);
    }
}

int main(void) {
    char command[BUFFER_SIZE];
    ssize_t bytes_read;
    int status = 0;
    int has_previous_cmd = 0;

    display_message(WELCOME_MSG);

    while (1) {
        display_prompt(has_previous_cmd, status);

        // Read user input from standard input
        bytes_read = read(STDIN_FILENO, command, BUFFER_SIZE - 1);
        if (bytes_read <= 0) {
            // Handle Ctrl+D (EOF) or read error
            display_message("\n");
            break;
        }

        // Replace the trailing newline '\n' with null terminator '\0'
        command[bytes_read - 1] = '\0';

        // Ignore empty input (just pressing Enter)
        if (bytes_read == 1) {
            continue;
        }

        // Exit condition
        if (strncmp(command, "exit", BUFFER_SIZE) == 0) {
            display_message("Bye bye...\n");
            break;
        }

        // Create a child process to execute external commands
        pid_t pid = fork();
        if (pid == 0) {
            // Child process: execute simple command without arguments
            execlp(command, command, (char *)NULL);
            // If execlp returns, an error occurred
            display_message("Command not found\n");
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            // Parent process: wait for the child to finish and save status
            waitpid(pid, &status, 0);
            has_previous_cmd = 1;
        }
    }

    return EXIT_SUCCESS;
}
