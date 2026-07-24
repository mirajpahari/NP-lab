#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Thread function
void *handle_client(void *arg)
{
    int client_socket = *(int *)arg;
    free(arg);

    char buffer[BUFFER_SIZE];
    int bytes_received;

    memset(buffer, 0, BUFFER_SIZE);

    bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);

    if (bytes_received > 0)
    {
        buffer[bytes_received] = '\0';

        printf("\n=====================================\n");
        printf("Thread ID      : %lu\n", (unsigned long)pthread_self());
        printf("Client Message : %s\n", buffer);

        char reply[] = "Message received by Multithreaded Server";

        send(client_socket,
             reply,
             strlen(reply),
             0);

        printf("Reply Sent\n");
        printf("=====================================\n");
    }

    close(client_socket);
    pthread_exit(NULL);
}

int main()
{
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    pthread_t thread_id;
    int opt = 1;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Reuse address
    if (setsockopt(server_socket,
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
    if (bind(server_socket,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_socket, 5) < 0)
    {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("=====================================\n");
    printf("Multithreaded Server Started\n");
    printf("Listening on Port %d\n", PORT);
    printf("=====================================\n");

    while (1)
    {
        client_socket = accept(server_socket,
                               (struct sockaddr *)&client_addr,
                               &client_len);

        if (client_socket < 0)
        {
            perror("Accept failed");
            continue;
        }

        printf("\nClient Connected : %s:%d\n",
               inet_ntoa(client_addr.sin_addr),
               ntohs(client_addr.sin_port));

        int *new_socket = malloc(sizeof(int));

        if (new_socket == NULL)
        {
            perror("Memory allocation failed");
            close(client_socket);
            continue;
        }

        *new_socket = client_socket;

        if (pthread_create(&thread_id,
                           NULL,
                           handle_client,
                           (void *)new_socket) != 0)
        {
            perror("Thread creation failed");
            close(client_socket);
            free(new_socket);
            continue;
        }

        // Automatically clean thread resources
        pthread_detach(thread_id);
    }

    close(server_socket);

    return 0;
}