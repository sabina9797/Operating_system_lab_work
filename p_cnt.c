#include <stdio.h>
#include <stdlib.h>

int main(int totalArg, char *input[])
{
    int i;

    for(i = 0; i < totalArg; i++)
    {
        printf("%s\n", input[i]);
    }

    return 0;
}