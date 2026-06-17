#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
#define MAX_COMMANDS 16

typedef struct {
    char *args[MAX_ARGS];
    char *infile;
    char *outfile;
    int append;
} Command;

typedef struct {
    Command commands[MAX_COMMANDS];
    int count;
} Pipeline;

static void sigint_handler(int sig) {
    (void)sig;
    write(STDOUT_FILENO, "\n$ ", 3);
}

static int parse_line(char *line, Pipeline *p) {
    p->count = 0;
    char *cmd_strs[MAX_COMMANDS];
    int cmd_count = 0;

    cmd_strs[cmd_count++] = line;
    for (char *c = line; *c; c++) {
        if (*c == '|') {
            *c = '\0';
            if (cmd_count >= MAX_COMMANDS) return -1;
            cmd_strs[cmd_count++] = c + 1;
        }
    }

    for (int i = 0; i < cmd_count; i++) {
        Command *cmd = &p->commands[p->count++];
        memset(cmd, 0, sizeof(*cmd));
        cmd->infile = NULL;
        cmd->outfile = NULL;
        cmd->append = 0;

        char *token = strtok(cmd_strs[i], " \t");
        int argc = 0;

        while (token && argc < MAX_ARGS - 1) {
            if (strcmp(token, ">") == 0) {
                token = strtok(NULL, " \t");
                if (token) cmd->outfile = token;
            } else if (strcmp(token, ">>") == 0) {
                token = strtok(NULL, " \t");
                if (token) {
                    cmd->outfile = token;
                    cmd->append = 1;
                }
            } else if (strcmp(token, "<") == 0) {
                token = strtok(NULL, " \t");
                if (token) cmd->infile = token;
            } else {
                cmd->args[argc++] = token;
            }
            token = strtok(NULL, " \t");
        }
        cmd->args[argc] = NULL;
    }

    return 0;
}

static int exec_command(Command *cmd, int in_fd, int out_fd) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    }
    if (pid == 0) {
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);

        if (in_fd != STDIN_FILENO) {
            dup2(in_fd, STDIN_FILENO);
            close(in_fd);
        }
        if (out_fd != STDOUT_FILENO) {
            dup2(out_fd, STDOUT_FILENO);
            close(out_fd);
        }

        if (cmd->infile) {
            int fd = open(cmd->infile, O_RDONLY);
            if (fd == -1) {
                perror(cmd->infile);
                _exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        if (cmd->outfile) {
            int flags = O_WRONLY | O_CREAT;
            flags |= cmd->append ? O_APPEND : O_TRUNC;
            int fd = open(cmd->outfile, flags, 0644);
            if (fd == -1) {
                perror(cmd->outfile);
                _exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        // close all fds > 2 to avoid leaks
        for (int i = 3; i < 1024; i++) close(i);

        execvp(cmd->args[0], cmd->args);
        perror(cmd->args[0]);
        _exit(127);
    }
    return pid;
}

static int run_pipeline(Pipeline *p) {
    int in_fd = STDIN_FILENO;
    pid_t pids[MAX_COMMANDS];
    int pid_count = 0;

    for (int i = 0; i < p->count; i++) {
        int pipe_fd[2];
        int out_fd = STDOUT_FILENO;

        if (i < p->count - 1) {
            if (pipe(pipe_fd) == -1) {
                perror("pipe");
                return -1;
            }
            out_fd = pipe_fd[1];
        }

        pid_t pid = exec_command(&p->commands[i], in_fd, out_fd);
        if (pid == -1) return -1;
        pids[pid_count++] = pid;

        if (in_fd != STDIN_FILENO) close(in_fd);
        if (out_fd != STDOUT_FILENO) close(out_fd);
        in_fd = pipe_fd[0];
    }

    int last_status = 0;
    for (int i = 0; i < pid_count; i++) {
        int status;
        waitpid(pids[i], &status, 0);
        if (WIFEXITED(status)) {
            last_status = WEXITSTATUS(status);
        }
    }
    return last_status;
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = sigint_handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    signal(SIGQUIT, SIG_IGN);

    char line[MAX_LINE];
    Pipeline p;

    while (1) {
        printf("$ ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "exit") == 0) {
            break;
        }

        char *trim = line;
        while (*trim == ' ' || *trim == '\t') trim++;
        if (*trim == '\0') continue;

        if (strncmp(trim, "cd", 2) == 0 && (trim[2] == '\0' || trim[2] == ' ')) {
            char *path = trim + 2;
            while (*path == ' ') path++;
            if (*path == '\0') path = getenv("HOME");
            if (!path) path = "/";
            if (chdir(path) == -1) {
                perror("cd");
            }
            continue;
        }

        if (parse_line(trim, &p) == -1) {
            fprintf(stderr, "Too many commands\n");
            continue;
        }

        if (p.count == 0) continue;

        run_pipeline(&p);
    }

    return 0;
}
