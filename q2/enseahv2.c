#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define TIME_BUFFER_SIZE 64
#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "

void display_message(const char *msg) {
    write(STDOUT_FILENO, msg, strnlen(msg, BUFFER_SIZE));
}

void hour(void) {
    time_t raw_time;
    struct tm *time_info;
    char time_str[TIME_BUFFER_SIZE];

    // Get current system timestamp and convert to local time
    time(&raw_time);
    time_info = localtime(&raw_time);

    if (time_info != NULL) {
        // Format time as HH:MM:SS followed by a newline
        size_t len = strftime(time_str, TIME_BUFFER_SIZE, "%H:%M:%S\n", time_info);
        if (len > 0) {
            write(STDOUT_FILENO, time_str, len);
        }
    }
}

int main(void) {
    char command[BUFFER_SIZE];
    ssize_t bytes_read;

    display_message(WELCOME_MSG);

    while (1) {
        display_message(PROMPT);

        // Read user input from standard input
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

        // Built-in command: display current PC time
        if (strncmp(command, "hour", BUFFER_SIZE) == 0) {
            hour();
            continue;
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
            // Parent process: wait for the child to finish
            int status;
            waitpid(pid, &status, 0);
        }
    }

    return EXIT_SUCCESS;
}