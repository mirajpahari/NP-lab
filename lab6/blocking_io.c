#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    char buffer[1024];

    printf("========== Blocking I/O ==========\n");
    printf("Type something and press Enter:\n");

    // Blocks until user enters input
    if (read(STDIN_FILENO, buffer, sizeof(buffer)) < 0)
    {
        perror("read");
        return 1;
    }

    printf("\nYou entered: %s", buffer);

    return 0;
}