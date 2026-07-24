#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main()
{
    char buffer[BUFFER_SIZE];
    int flags;

    printf("=====================================\n");
    printf("      Non-Blocking I/O Demo\n");
    printf("=====================================\n");

    // Get current file status flags
    flags = fcntl(STDIN_FILENO, F_GETFL, 0);

    if (flags == -1)
    {
        perror("fcntl");
        return 1;
    }

    // Set stdin to non-blocking mode
    if (fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK) == -1)
    {
        perror("fcntl");
        return 1;
    }

    printf("Type something within 10 seconds...\n");

    for (int i = 10; i > 0; i--)
    {
        printf("Time remaining: %d seconds\r", i);
        fflush(stdout);

        memset(buffer, 0, BUFFER_SIZE);

        int bytes = read(STDIN_FILENO, buffer, BUFFER_SIZE - 1);

        if (bytes > 0)
        {
            buffer[bytes] = '\0';

            printf("\n\nYou entered: %s\n", buffer);

            // Restore blocking mode
            fcntl(STDIN_FILENO, F_SETFL, flags);

            return 0;
        }

        if (bytes == -1 && errno != EAGAIN && errno != EWOULDBLOCK)
        {
            perror("read");

            // Restore blocking mode
            fcntl(STDIN_FILENO, F_SETFL, flags);

            return 1;
        }

        sleep(1);
    }

    printf("\n\nNo input received.\n");

    // Restore original blocking mode
    fcntl(STDIN_FILENO, F_SETFL, flags);

    return 0;
}