#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 1024

void sigio_handler(int sig)
{
    char buffer[BUFFER_SIZE];
    int bytes;

    bytes = read(STDIN_FILENO, buffer, BUFFER_SIZE - 1);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';

        printf("\n\nSignal Received (SIGIO)\n");
        printf("Input: %s\n", buffer);
    }
}

int main()
{
    int flags;

    printf("=====================================\n");
    printf("      Signal-Driven I/O Demo\n");
    printf("=====================================\n");

    // Register signal handler
    signal(SIGIO, sigio_handler);

    // Set this process as the owner of STDIN
    fcntl(STDIN_FILENO, F_SETOWN, getpid());

    // Get current file status flags
    flags = fcntl(STDIN_FILENO, F_GETFL);

    // Enable asynchronous and non-blocking I/O
    fcntl(STDIN_FILENO,
          F_SETFL,
          flags | O_ASYNC | O_NONBLOCK);

    printf("Type something and press Enter...\n");
    printf("Waiting for SIGIO signal...\n");

    while (1)
    {
        printf("Program is doing other work...\n");
        sleep(3);
    }

    return 0;
}