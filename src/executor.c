#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "executor.h"
#include "builtin.h"

void execute_command(Command *command)
{
    if (command == NULL || command->argc == 0)
        return;

    /*
     * Handle built-in commands directly
     * in the parent process.
     */
    if (is_builtin(command))
    {
        execute_builtin(command);
        return;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return;
    }

    /*
     * Child process.
     */
    if (pid == 0)
    {
        execvp(command->argv[0], command->argv);

        /*
         * execvp() only returns when there is an error.
         */
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    /*
     * Parent process waits for child.
     */
    if (waitpid(pid, NULL, 0) < 0)
        perror("waitpid");
}

void execute_pipeline(Pipeline *pipeline)
{
    if (pipeline == NULL || pipeline->count == 0)
        return;

    /*
     * If there is only one command,
     * use normal command execution.
     */
    if (pipeline->count == 1)
    {
        execute_command(&pipeline->commands[0]);
        return;
    }

    /*
     * File descriptor of the previous pipe's
     * read end.
     */
    int previous_fd = -1;

    /*
     * Store child process IDs so that
     * the parent can wait for all of them.
     */
    pid_t pids[MAX_COMMANDS];

    for (int i = 0; i < pipeline->count; i++)
    {
        int pipe_fd[2];

        /*
         * Every command except the last command
         * needs a pipe for its output.
         */
        if (i < pipeline->count - 1)
        {
            if (pipe(pipe_fd) < 0)
            {
                perror("pipe");
                return;
            }
        }

        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork");
            return;
        }

        /*
         * CHILD PROCESS
         */
        if (pid == 0)
        {
            /*
             * If this is not the first command,
             * connect stdin to the previous pipe.
             */
            if (previous_fd != -1)
            {
                if (dup2(previous_fd, STDIN_FILENO) < 0)
                {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }

            /*
             * If this is not the last command,
             * connect stdout to the current pipe.
             */
            if (i < pipeline->count - 1)
            {
                if (dup2(pipe_fd[1], STDOUT_FILENO) < 0)
                {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }

            /*
             * The child no longer needs the previous
             * pipe descriptor.
             */
            if (previous_fd != -1)
                close(previous_fd);

            /*
             * The child no longer needs the original
             * current pipe descriptors after dup2().
             */
            if (i < pipeline->count - 1)
            {
                close(pipe_fd[0]);
                close(pipe_fd[1]);
            }

            /*
             * Execute the command.
             */
            execvp(
                pipeline->commands[i].argv[0],
                pipeline->commands[i].argv
            );

            /*
             * execvp() failed.
             */
            perror("execvp");
            exit(EXIT_FAILURE);
        }

        /*
         * PARENT PROCESS
         */

        pids[i] = pid;

        /*
         * The parent no longer needs the previous
         * pipe read descriptor.
         */
        if (previous_fd != -1)
            close(previous_fd);

        /*
         * For all commands except the last one:
         *
         * Keep the read end.
         * Close the write end.
         */
        if (i < pipeline->count - 1)
        {
            close(pipe_fd[1]);

            previous_fd = pipe_fd[0];
        }
    }

    /*
     * After creating all children, the parent
     * no longer needs the last remaining pipe.
     */
    if (previous_fd != -1)
        close(previous_fd);

    /*
     * Wait for every child.
     */
    for (int i = 0; i < pipeline->count; i++)
    {
        if (waitpid(pids[i], NULL, 0) < 0)
            perror("waitpid");
    }
}
