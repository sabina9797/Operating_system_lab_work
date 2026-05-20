#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    int parentToChild[2];
    int childToParent[2];

    if (pipe(parentToChild) == -1 || pipe(childToParent) == -1)
    {
        perror("Pipe creation error");
        return 1;
    }

    pid_t process = fork();

    if (process < 0)
    {
        perror("Fork error");
        return 1;
    }

    int value, square;

    if (process == 0)
    {
        // CHILD PROCESS
        close(parentToChild[1]);
        close(childToParent[0]);

        read(parentToChild[0], &value, sizeof(value));

        printf("Child got value: %d\n", value);

        square = value * value;

        write(childToParent[1], &square, sizeof(square));

        close(parentToChild[0]);
        close(childToParent[1]);
    }
    else
    {
        // PARENT PROCESS
        value = 7;

        close(parentToChild[0]);
        close(childToParent[1]);

        write(parentToChild[1], &value, sizeof(value));

        read(childToParent[0], &square, sizeof(square));

        printf("Parent received result: %d\n", square);

        close(parentToChild[1]);
        close(childToParent[0]);
    }

    return 0;
}