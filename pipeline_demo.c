#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int pipe_fd[2];

    if (pipe(pipe_fd) < 0)
    {
        perror("pipe");
        return 1;
    }

    /*
     * First child: ls
     */
    pid_t first = fork();

    if (first < 0)
    {
        perror("fork");
        return 1;
    }

    if (first == 0)
    {
        /*
         * Send stdout into the pipe.
         */
        if (dup2(pipe_fd[1], STDOUT_FILENO) < 0)
        {
            perror("dup2");
            exit(EXIT_FAILURE);
        }

        close(pipe_fd[0]);
        close(pipe_fd[1]);

        execlp("ls", "ls", NULL);

        perror("execlp");
        exit(EXIT_FAILURE);
    }

    /*
     * Second child: wc -l
     */
    pid_t second = fork();

    if (second < 0)
    {
        perror("fork");
        return 1;
    }

    if (second == 0)
    {
        /*
         * Take stdin from the pipe.
         */
        if (dup2(pipe_fd[0], STDIN_FILENO) < 0)
        {
            perror("dup2");
            exit(EXIT_FAILURE);
        }

        close(pipe_fd[0]);
        close(pipe_fd[1]);

        execlp("wc", "wc", "-l", NULL);

        perror("execlp");
        exit(EXIT_FAILURE);
    }

    /*
     * Parent doesn't use the pipe.
     */
    close(pipe_fd[0]);
    close(pipe_fd[1]);

    /*
     * Wait for both children.
     */
    waitpid(first, NULL, 0);
    waitpid(second, NULL, 0);

    return 0;
}
