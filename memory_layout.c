#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

/*
 * DATA segment:
 * initialized global variable.
 */
int initialized_global = 42;

/*
 * BSS segment:
 * uninitialized global variable.
 */
int uninitialized_global;

/*
 * RODATA segment:
 * constant string.
 */
const char read_only_data[] = "ShellForge RODATA";

/*
 * TEXT segment:
 * function code resides in the text/code segment.
 */
void text_function(void)
{
    printf("Inside text_function()\n");
}

int main(int argc, char *argv[])
{
    /*
     * STACK:
     * local variable.
     */
    int stack_variable = 100;

    /*
     * HEAP:
     * dynamically allocated memory.
     */
    int *heap_variable = malloc(sizeof(int));

    if (heap_variable == NULL)
    {
        perror("malloc");
        return 1;
    }

    *heap_variable = 200;

    /*
     * MMAP:
     * create an anonymous memory mapping.
     */
    void *mapped_memory = mmap(
        NULL,
        4096,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if (mapped_memory == MAP_FAILED)
    {
        perror("mmap");
        free(heap_variable);
        return 1;
    }

    printf("\n");
    printf("====================================\n");
    printf(" ShellForge Process Memory Layout\n");
    printf("====================================\n\n");

    /*
     * Process ID.
     */
    printf("PID   : %d\n\n", getpid());

    /*
     * TEXT.
     */
    printf("TEXT  : %p\n",
           (void *)text_function);

    /*
     * RODATA.
     */
    printf("RODATA: %p\n",
           (void *)read_only_data);

    /*
     * DATA.
     */
    printf("DATA  : %p\n",
           (void *)&initialized_global);

    /*
     * BSS.
     */
    printf("BSS   : %p\n",
           (void *)&uninitialized_global);

    /*
     * STACK.
     */
    printf("STACK : %p\n",
           (void *)&stack_variable);

    /*
     * HEAP.
     */
    printf("HEAP  : %p\n",
           (void *)heap_variable);

    /*
     * MMAP.
     */
    printf("MMAP  : %p\n",
           mapped_memory);

    /*
     * Program arguments.
     */
    printf("\nArguments:\n");

    for (int i = 0; i < argc; i++)
    {
        printf("argv[%d] = %s\n", i, argv[i]);
    }

    /*
     * Show command for /proc/PID/maps.
     */
    printf("\nProcess memory map:\n");
    printf("cat /proc/%d/maps\n", getpid());

    /*
     * Keep the process alive so that another
     * terminal can inspect /proc/PID/maps.
     */
    printf("\nPress Enter to exit...\n");
    getchar();

    /*
     * Release mmap memory.
     */
    if (munmap(mapped_memory, 4096) < 0)
        perror("munmap");

    /*
     * Release heap memory.
     */
    free(heap_variable);

    return 0;
}
