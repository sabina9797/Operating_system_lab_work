#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int pipe_fd[2];
    pid_t first_child, second_child;

    if (pipe(pipe_fd) == -1)
    {
        perror("Pipe error");
        return 1;
    }

    // -------- First Child: ls --------
    first_child = fork();

    if (first_child < 0)
    {
        perror("Fork error");
        return 1;
    }

    if (first_child == 0)
    {
        dup2(pipe_fd[1], STDOUT_FILENO);

        close(pipe_fd[0]);
        close(pipe_fd[1]);

        execlp("ls", "ls", NULL);

        perror("ls execution failed");
        exit(1);
    }

    // -------- Second Child: grep --------
    second_child = fork();

    if (second_child < 0)
    {
        perror("Fork error");
        return 1;
    }

    if (second_child == 0)
    {
        dup2(pipe_fd[0], STDIN_FILENO);

        close(pipe_fd[1]);
        close(pipe_fd[0]);

        execlp("grep", "grep", ".c", NULL);

        perror("grep execution failed");
        exit(1);
    }

    // -------- Parent --------
    close(pipe_fd[0]);
    close(pipe_fd[1]);

    sleep(2);

    return 0;
}