#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    int pipe_fd[2];
    pid_t process_id;

    char msg_to_child[] = "Hello from Parent Process via Pipe!";
    char recv_buffer[100];

    if (pipe(pipe_fd) == -1)
    {
        perror("Pipe creation failed");
        return 1;
    }

    process_id = fork();

    if (process_id < 0)
    {
        perror("Fork failed");
        return 1;
    }

    if (process_id == 0)
    {
        // CHILD PROCESS
        close(pipe_fd[1]);

        read(pipe_fd[0], recv_buffer, sizeof(recv_buffer));

        printf("Child got message: %s\n", recv_buffer);

        close(pipe_fd[0]);
    }
    else
    {
        // PARENT PROCESS
        close(pipe_fd[0]);

        write(pipe_fd[1], msg_to_child, strlen(msg_to_child) + 1);

        printf("Parent: message successfully sent.\n");

        close(pipe_fd[1]);
    }

    return 0;
}