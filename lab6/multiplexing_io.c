#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/select.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main()
{
    fd_set readfds;
    struct timeval timeout;
    char buffer[BUFFER_SIZE];

    printf("=====================================\n");
    printf("      I/O Multiplexing using select()\n");
    printf("=====================================\n");

    printf("Type something within 10 seconds...\n");

    while (1)
    {
        // Clear the descriptor set
        FD_ZERO(&readfds);

        // Add standard input (keyboard)
        FD_SET(STDIN_FILENO, &readfds);

        // Set timeout
        timeout.tv_sec = 10;
        timeout.tv_usec = 0;

        // Wait for input
        int activity = select(STDIN_FILENO + 1,
                              &readfds,
                              NULL,
                              NULL,
                              &timeout);

        if (activity < 0)
        {
            perror("select");
            return 1;
        }
        else if (activity == 0)
        {
            printf("\nTimeout! No input received in 10 seconds.\n");
            break;
        }
        else
        {
            if (FD_ISSET(STDIN_FILENO, &readfds))
            {
                memset(buffer, 0, BUFFER_SIZE);

                if (fgets(buffer, BUFFER_SIZE, stdin) != NULL)
                {
                    printf("\nYou entered: %s", buffer);
                }

                break;
            }
        }
    }

    return 0;
}