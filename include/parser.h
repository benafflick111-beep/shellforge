#ifndef PARSER_H
#define PARSER_H

#include "token.h"

#define MAX_ARGS 64
#define MAX_COMMANDS 16

typedef struct {
    char *argv[MAX_ARGS];
    int argc;
} Command;

typedef struct {
    Command commands[MAX_COMMANDS];
    int count;
} Pipeline;

int parse_command(Token tokens[], int token_count, Command *command);

int parse_pipeline(char *input, Pipeline *pipeline);

#endif
