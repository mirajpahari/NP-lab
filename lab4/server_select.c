#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main()
{
    int server_socket, new_socket;
    int client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    fd_set readfds;

    int opt = 1;
    int max_sd;
    int activity;
    int i;

    char buffer[BUFFER_SIZE];

    // Initialize client sockets
    for(i = 0; i < MAX_CLIENTS; i++)
        client_socket[i] = 0;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(server_socket < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Allow address reuse
    if(setsockopt(server_socket, SOL_SOCKET,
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
    printf("Server Started Using select()\n");
    printf("Listening on Port %d\n", PORT);
    printf("=====================================\n");

    client_len = sizeof(client_addr);

    while(1)
    {
        FD_ZERO(&readfds);

        FD_SET(server_socket, &readfds);

        max_sd = server_socket;

        // Add all client sockets
        for(i = 0; i < MAX_CLIENTS; i++)
        {
            int sd = client_socket[i];

            if(sd > 0)
                FD_SET(sd, &readfds);

            if(sd > max_sd)
                max_sd = sd;
        }

        activity = select(max_sd + 1,
                          &readfds,
                          NULL,
                          NULL,
                          NULL);

        if(activity < 0)
        {
            perror("select");
            continue;
        }

        // New connection
        if(FD_ISSET(server_socket, &readfds))
        {
            new_socket = accept(server_socket,
                                (struct sockaddr *)&client_addr,
                                &client_len);

            if(new_socket < 0)
            {
                perror("accept");
                continue;
            }

            printf("\nNew Client Connected: %s:%d\n",
                   inet_ntoa(client_addr.sin_addr),
                   ntohs(client_addr.sin_port));

            for(i = 0; i < MAX_CLIENTS; i++)
            {
                if(client_socket[i] == 0)
                {
                    client_socket[i] = new_socket;
                    break;
                }
            }
        }

        // Handle existing clients
        for(i = 0; i < MAX_CLIENTS; i++)
        {
            int sd = client_socket[i];

            if(sd > 0 && FD_ISSET(sd, &readfds))
            {
                memset(buffer, 0, BUFFER_SIZE);

                int bytes = recv(sd,
                                 buffer,
                                 BUFFER_SIZE - 1,
                                 0);

                if(bytes <= 0)
                {
                    printf("Client Disconnected\n");

                    close(sd);

                    client_socket[i] = 0;
                }
                else
                {
                    buffer[bytes] = '\0';

                    printf("Received: %s\n", buffer);

                    char reply[BUFFER_SIZE];

                    snprintf(reply,
                             sizeof(reply),
                             "Server Reply");

                    send(sd,
                         reply,
                         strlen(reply),
                         0);
                }
            }
        }
    }

    close(server_socket);

    return 0;
}