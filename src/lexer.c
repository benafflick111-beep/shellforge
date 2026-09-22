#include <stdio.h>
#include <string.h>

#include "lexer.h"

int tokenize(char *input, Token tokens[], int max_tokens)
{
    int count = 0;

    char *token = strtok(input, " \t\n");

    while (token != NULL && count < max_tokens)
    {
        tokens[count].value = token;
        count++;

        token = strtok(NULL, " \t\n");
    }

    return count;
}
