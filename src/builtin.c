#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "builtin.h"
#include "history.h"

int is_builtin(Command *command)
{
    if (command == NULL || command->argc == 0)
        return 0;

    return strcmp(command->argv[0], "cd") == 0 ||
           strcmp(command->argv[0], "pwd") == 0 ||
           strcmp(command->argv[0], "echo") == 0 ||
           strcmp(command->argv[0], "help") == 0 ||
           strcmp(command->argv[0], "history") == 0 ||
           strcmp(command->argv[0], "exit") == 0;
}

int execute_builtin(Command *command)
{
    if (strcmp(command->argv[0], "cd") == 0)
    {
        const char *path;

        if (command->argc < 2)
            path = getenv("HOME");
        else
            path = command->argv[1];

        if (chdir(path) != 0)
            perror("cd");

        return 1;
    }

    if (strcmp(command->argv[0], "pwd") == 0)
    {
        char cwd[1024];

        if (getcwd(cwd, sizeof(cwd)) != NULL)
            printf("%s\n", cwd);
        else
            perror("pwd");

        return 1;
    }

    if (strcmp(command->argv[0], "echo") == 0)
    {
        for (int i = 1; i < command->argc; i++)
        {
            printf("%s", command->argv[i]);

            if (i < command->argc - 1)
                printf(" ");
        }

        printf("\n");

        return 1;
    }

    if (strcmp(command->argv[0], "help") == 0)
    {
        printf("ShellForge built-in commands:\n");
        printf("  cd       Change directory\n");
        printf("  pwd      Print working directory\n");
        printf("  echo     Print text\n");
        printf("  history  Show command history\n");
        printf("  help     Show this help message\n");
        printf("  exit     Exit ShellForge\n");

        return 1;
    }

    if (strcmp(command->argv[0], "history") == 0)
    {
        show_history();
        return 1;
    }

    if (strcmp(command->argv[0], "exit") == 0)
    {
        free_history();
        exit(0);
    }

    return 0;
}
