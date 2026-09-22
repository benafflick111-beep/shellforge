
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "expand.h"

void expand_variables(char *input, char *output, int output_size)
{
    int i = 0;
    int j = 0;

    while (input[i] != '\0' && j < output_size - 1)
    {
        if (input[i] == '$')
        {
            i++;

            char variable[128];
            int k = 0;

            while (input[i] != '\0' &&
                   (isalnum((unsigned char)input[i]) || input[i] == '_') &&
                   k < (int)sizeof(variable) - 1)
            {
                variable[k++] = input[i++];
            }

            variable[k] = '\0';

            char *value = getenv(variable);

            if (value != NULL)
            {
                for (int x = 0; value[x] != '\0' &&
                     j < output_size - 1; x++)
                {
                    output[j++] = value[x];
                }
            }
        }
        else
        {
            output[j++] = input[i++];
        }
    }

    output[j] = '\0';
}
