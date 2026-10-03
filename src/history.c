#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "history.h"

static char *history[MAX_HISTORY];
static int history_count = 0;

void add_history(const char *command)
{
    if (command == NULL || command[0] == '\0')
        return;

    if (history_count == MAX_HISTORY)
    {
        free(history[0]);

        for (int i = 1; i < MAX_HISTORY; i++)
            history[i - 1] = history[i];

        history_count--;
    }

    history[history_count] = strdup(command);
    history_count++;
}

void show_history(void)
{
    for (int i = 0; i < history_count; i++)
        printf("%d  %s\n", i + 1, history[i]);
}

void free_history(void)
{
    for (int i = 0; i < history_count; i++)
        free(history[i]);
}
