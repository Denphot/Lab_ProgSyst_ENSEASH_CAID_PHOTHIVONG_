#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\n"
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
    }
    return 0;
}

