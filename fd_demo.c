#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("stdin  = %d\n", STDIN_FILENO);
    printf("stdout = %d\n", STDOUT_FILENO);
    printf("stderr = %d\n", STDERR_FILENO);

    return 0;
}
