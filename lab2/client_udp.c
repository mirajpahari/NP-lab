#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int client_socket;

    char buffer[BUFFER_SIZE];

    struct sockaddr_in server_addr;

    // Create UDP socket
    client_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if (client_socket < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter Message: ");
    fgets(buffer, BUFFER_SIZE, stdin);

    sendto(client_socket,
           buffer,
           strlen(buffer),
           0,
           (struct sockaddr *)&server_addr,
           sizeof(server_addr));

    memset(buffer, 0, BUFFER_SIZE);

    socklen_t server_len = sizeof(server_addr);

    int bytes_received = recvfrom(client_socket,
                                  buffer,
                                  BUFFER_SIZE,
                                  0,
                                  (struct sockaddr *)&server_addr,
                                  &server_len);

    if (bytes_received > 0)
    {
        buffer[bytes_received] = '\0';

        printf("\nServer Reply: %s\n", buffer);
    }

    close(client_socket);

    return 0;
}