#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int client_socket;

    struct sockaddr_in server_addr;

    char buffer[BUFFER_SIZE];

    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (client_socket < 0)
    {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect
    if (connect(client_socket,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }

    printf("Enter Message: ");
    fgets(buffer, BUFFER_SIZE, stdin);

    send(client_socket,
         buffer,
         strlen(buffer),
         0);

    int bytes_received = recv(client_socket,
                              buffer,
                              BUFFER_SIZE - 1,
                              0);

    if (bytes_received > 0)
    {
        buffer[bytes_received] = '\0';

        printf("\nServer Reply: %s\n", buffer);
    }

    close(client_socket);

    return 0;
}