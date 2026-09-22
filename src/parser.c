#include <stdio.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"

int parse_command(Token tokens[], int token_count, Command *command)
{
    if (command == NULL)
        return -1;

    command->argc = 0;

    for (int i = 0;
         i < token_count && i < MAX_ARGS - 1;
         i++)
    {
        command->argv[command->argc] = tokens[i].value;
        command->argc++;
    }

    command->argv[command->argc] = NULL;

    return 0;
}

int parse_pipeline(char *input, Pipeline *pipeline)
{
    if (input == NULL || pipeline == NULL)
        return -1;

    pipeline->count = 0;

    char *start = input;

    while (*start != '\0' &&
           pipeline->count < MAX_COMMANDS)
    {
        char *pipe_pos = strchr(start, '|');

        /*
         * Temporarily terminate the current command
         * at the pipe character.
         */
        if (pipe_pos != NULL)
            *pipe_pos = '\0';

        Token tokens[MAX_TOKENS];

        int token_count =
            tokenize(start, tokens, MAX_TOKENS);

        if (token_count > 0)
        {
            if (parse_command(
                    tokens,
                    token_count,
                    &pipeline->commands[pipeline->count]
                ) != 0)
            {
                return -1;
            }

            pipeline->count++;
        }

        /*
         * No more pipes.
         */
        if (pipe_pos == NULL)
            break;

        /*
         * Move to the command after '|'.
         */
        start = pipe_pos + 1;
    }

    return 0;
}
