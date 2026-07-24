#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int server_socket;

// Signal Handler
void signal_handler(int sig)
{
    printf("\n\nSIGINT Received (Ctrl + C)\n");
    printf("Closing server socket...\n");

    close(server_socket);

    printf("Server terminated successfully.\n");

    exit(0);
}

int main()
{
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    int client_socket;
    char buffer[BUFFER_SIZE];
    int opt = 1;

    // Register SIGINT handler
    signal(SIGINT, signal_handler);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(server_socket < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Reuse address
    if(setsockopt(server_socket,
                  SOL_SOCKET,
                  SO_REUSEADDR,
                  &opt,
                  sizeof(opt)) < 0)
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if(bind(server_socket,
            (struct sockaddr *)&server_addr,
            sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if(listen(server_socket, 5) < 0)
    {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("=====================================\n");
    printf("Server Started\n");
    printf("Listening on Port %d\n", PORT);
    printf("Press Ctrl + C to terminate.\n");
    printf("=====================================\n");

    client_len = sizeof(client_addr);

    while(1)
    {
        client_socket = accept(server_socket,
                               (struct sockaddr *)&client_addr,
                               &client_len);

        if(client_socket < 0)
        {
            perror("Accept failed");
            continue;
        }

        printf("\nClient Connected: %s\n",
               inet_ntoa(client_addr.sin_addr));

        memset(buffer, 0, BUFFER_SIZE);

        int bytes = recv(client_socket,
                         buffer,
                         BUFFER_SIZE - 1,
                         0);

        if(bytes > 0)
        {
            buffer[bytes] = '\0';

            printf("Client Message: %s\n", buffer);

            char reply[] = "Message received successfully.";

            send(client_socket,
                 reply,
                 strlen(reply),
                 0);
        }

        close(client_socket);
    }

    close(server_socket);

    return 0;
}