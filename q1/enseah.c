#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "

void display_message(const char *msg) {
    write(STDOUT_FILENO, msg, strnlen(msg, BUFFER_SIZE));
}

int main(void) {
    char command[BUFFER_SIZE];
    ssize_t bytes_read;

    display_message(WELCOME_MSG);

    while (1) {
        display_message(PROMPT);
// Read user input from standard inputchmod +x enseash
        bytes_read = read(STDIN_FILENO, command, BUFFER_SIZE - 1);
        if (bytes_read <= 0) {
            // Handle Ctrl+D (EOF) or read error
            display_message("\n");
            break;
        }

// Replace the trailing newline '\n' with null terminator '\0'
        command[bytes_read - 1] = '\0';

        // Exit condition
        if (strncmp(command, "exit", BUFFER_SIZE) == 0) {
            display_message("Bye bye...\n");
            break;
        }

// Create a child process to execute the command
        pid_t pid = fork();
        if (pid == 0) {
            // Child process: execute simple command without arguments
            execlp(command, command, (char *)NULL);
            // If execlp returns, an error occurred
display_message("Command not found\n");
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            // Parent process: wait for the child to finish
            int status;
            waitpid(pid, &status, 0);
        }
    }

    return EXIT_SUCCESS;
}




