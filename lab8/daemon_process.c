#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

int main()
{
    pid_t pid;

    // First fork
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // Parent exits
    if (pid > 0)
    {
        printf("Daemon Process Started.\n");
        exit(EXIT_SUCCESS);
    }

    // Create new session
    if (setsid() < 0)
    {
        perror("setsid failed");
        exit(EXIT_FAILURE);
    }

    // Second fork
    pid = fork();

    if (pid < 0)
    {
        perror("Second fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0)
    {
        exit(EXIT_SUCCESS);
    }

    // Set file permissions
    umask(0);

    // Change working directory
    chdir("/");

    // Close standard file descriptors
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    // Open log file
    int fd = open("/tmp/daemon_log.txt",
                  O_WRONLY | O_CREAT | O_APPEND,
                  0644);

    if (fd < 0)
    {
        exit(EXIT_FAILURE);
    }

    // Daemon loop
    while (1)
    {
        time_t now = time(NULL);

        dprintf(fd,
                "Daemon running at: %s",
                ctime(&now));

        fsync(fd);

        sleep(5);
    }

    close(fd);

    return 0;
}