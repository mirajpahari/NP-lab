#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int server_socket;
    char buffer[BUFFER_SIZE];

    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create UDP socket
    server_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if (server_socket < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("=====================================\n");
    printf("UDP Server Started...\n");
    printf("Listening on Port %d\n", PORT);
    printf("=====================================\n");

    while (1)
    {
        memset(buffer, 0, BUFFER_SIZE);

        int bytes_received = recvfrom(server_socket,
                                      buffer,
                                      BUFFER_SIZE,
                                      0,
                                      (struct sockaddr *)&client_addr,
                                      &client_len);

        if (bytes_received < 0)
        {
            perror("Receive failed");
            continue;
        }

        buffer[bytes_received] = '\0';

        printf("\nMessage from Client: %s\n", buffer);

        char reply[] = "Message received successfully by UDP Server";

        sendto(server_socket,
               reply,
               strlen(reply),
               0,
               (struct sockaddr *)&client_addr,
               client_len);
    }

    close(server_socket);

    return 0;
}