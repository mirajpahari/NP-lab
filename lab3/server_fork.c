#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Prevent zombie processes
void sigchld_handler(int sig)
{
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

// Function to handle client
void handle_client(int client_socket)
{
    char buffer[BUFFER_SIZE];

    memset(buffer, 0, BUFFER_SIZE);

    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);

    if (bytes_received > 0)
    {
        buffer[bytes_received] = '\0';

        printf("\n====================================\n");
        printf("Child Process ID : %d\n", getpid());
        printf("Client Message   : %s\n", buffer);

        char reply[BUFFER_SIZE];

        sprintf(reply,
                "Message received by child process %d",
                getpid());

        send(client_socket,
             reply,
             strlen(reply),
             0);

        printf("Reply Sent\n");
        printf("====================================\n");
    }

    close(client_socket);
    exit(0);
}

int main()
{
    int server_socket, client_socket;

    struct sockaddr_in server_addr, client_addr;

    socklen_t client_len = sizeof(client_addr);

    // Install signal handler
    signal(SIGCHLD, sigchld_handler);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket < 0)
    {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;

    setsockopt(server_socket,
               SOL_SOCKET,
               SO_REUSEADDR,
               &opt,
               sizeof(opt));

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind Failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_socket, 5) < 0)
    {
        perror("Listen Failed");
        exit(EXIT_FAILURE);
    }

    printf("====================================\n");
    printf("Concurrent Server using fork()\n");
    printf("Parent PID : %d\n", getpid());
    printf("Listening on Port %d\n", PORT);
    printf("====================================\n");

    while (1)
    {
        client_socket = accept(server_socket,
                               (struct sockaddr *)&client_addr,
                               &client_len);

        if (client_socket < 0)
        {
            perror("Accept Failed");
            continue;
        }

        printf("\nClient Connected : %s\n",
               inet_ntoa(client_addr.sin_addr));

        pid_t pid = fork();

        if (pid == 0)
        {
            // Child Process
            close(server_socket);
            handle_client(client_socket);
        }
        else if (pid > 0)
        {
            // Parent Process
            close(client_socket);
        }
        else
        {
            perror("Fork Failed");
            close(client_socket);
        }
    }

    close(server_socket);

    return 0;
}