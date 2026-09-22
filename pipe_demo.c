#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    int pipe_fd[2];

    if (pipe(pipe_fd) < 0)
    {
        perror("pipe");
        return 1;
    }

    const char *message = "Hello through pipe";

    if (write(pipe_fd[1],
               message,
               strlen(message) + 1) < 0)
    {
        perror("write");
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return 1;
    }

    char buffer[100];

    ssize_t bytes_read =
        read(pipe_fd[0], buffer, sizeof(buffer));

    if (bytes_read < 0)
    {
        perror("read");
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return 1;
    }

    printf("Received: %s\n", buffer);

    close(pipe_fd[0]);
    close(pipe_fd[1]);

    return 0;
}
