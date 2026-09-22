#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "history.h"
#include "parser.h"
#include "expand.h"
#include "executor.h"

#define MAX_INPUT 1024

int main(void)
{
    char input[MAX_INPUT];
    char expanded[MAX_INPUT];

    printf("ShellForge — C Unix Shell\n");
    printf("Type 'help' for available commands.\n");

    while (1)
    {
        printf("shellforge> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\n");
            break;
        }

        /*
         * Remove newline.
         */
        input[strcspn(input, "\n")] = '\0';

        /*
         * Ignore empty input.
         */
        if (strlen(input) == 0)
            continue;

        /*
         * Store command in history.
         */
        add_history(input);

        /*
         * Expand environment variables such as
         * $USER and $HOME.
         */
        expand_variables(
            input,
            expanded,
            sizeof(expanded)
        );

        /*
         * Parse the complete input into a pipeline.
         */
        Pipeline pipeline;

        if (parse_pipeline(expanded, &pipeline) != 0)
        {
            fprintf(stderr, "Pipeline parsing error\n");
            continue;
        }

        /*
         * Execute the pipeline.
         */
        execute_pipeline(&pipeline);
    }

    free_history();

    return 0;
}
