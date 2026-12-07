#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define INT_STR_SIZE 16
#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define DEFAULT_PROMPT "enseash % "
#define PROMPT_START "enseash ["
#define PROMPT_SEP ":"
#define PROMPT_END "] % "
#define EXIT_LABEL "exit"
#define SIGN_LABEL "sign"
#define ERR_CMD_NOT_FOUND "Command not found\n"
#define BYE_MSG "Bye bye...\n"

void display_message(const char *msg) {
    write(STDOUT_FILENO, msg, strnlen(msg, BUFFER_SIZE));
}

void display_int(int value) {
    char num_buf[INT_STR_SIZE];
    int idx = INT_STR_SIZE - 1;

    if (value == 0) {
        write(STDOUT_FILENO, "0", 1);
        return;
    }

    while (value > 0 && idx >= 0) {
        num_buf[idx--] = (char)('0' + (value % 10));
        value /= 10;
    }

    write(STDOUT_FILENO, &num_buf[idx + 1], (size_t)(INT_STR_SIZE - 1 - idx));
}

void display_status(const char *label, int code) {
    display_message(PROMPT_START);
    display_message(label);
    display_message(PROMPT_SEP);
    display_int(code);
    display_message(PROMPT_END);
}

void display_prompt(int has_previous_cmd, int status) {
    if (!has_previous_cmd) {
        display_message(DEFAULT_PROMPT);
        return;
    }

    if (WIFEXITED(status)) {
        display_status(EXIT_LABEL, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        display_status(SIGN_LABEL, WTERMSIG(status));
    }
}

ssize_t read_command(char *buffer) {
    ssize_t bytes_read = read(STDIN_FILENO, buffer, BUFFER_SIZE - 1);
    if (bytes_read > 0) {
        buffer[bytes_read - 1] = '\0';
    }
    return bytes_read;
}

int execute_command(const char *command) {
    int status = 0;
    pid_t pid = fork();

    if (pid == 0) {
        execlp(command, command, (char *)NULL);
        display_message(ERR_CMD_NOT_FOUND);
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    }

    return status;
}

int main(void) {
    char command[BUFFER_SIZE];
    int status = 0;
    int has_previous_cmd = 0;

    display_message(WELCOME_MSG);

    while (1) {
        display_prompt(has_previous_cmd, status);

        ssize_t bytes_read = read_command(command);
        if (bytes_read <= 0) {
            display_message("\n");
            break;
        }
        if (bytes_read == 1) {
            continue;
        }
        if (strncmp(command, EXIT_LABEL, BUFFER_SIZE) == 0) {
            display_message(BYE_MSG);
            break;
        }

        status = execute_command(command);
        has_previous_cmd = 1;
    }

    return EXIT_SUCCESS;
}
