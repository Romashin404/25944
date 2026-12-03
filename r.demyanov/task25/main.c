#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int channel[2];
    if (pipe(channel) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        close(channel[0]);
        close(channel[1]);
        return EXIT_FAILURE;
    }

    if (child == 0) {
        close(channel[0]);

        const char message[] = "Hello, World! MiXeD CaSe 123.\n";
        ssize_t written;
        do {
            written = write(channel[1], message, sizeof message - 1);
        } while (written == -1 && errno == EINTR);

        if (written == -1) {
            perror("write");
        }
        close(channel[1]);
        _exit(written == (ssize_t)(sizeof message - 1)
                  ? EXIT_SUCCESS
                  : EXIT_FAILURE);
    }

    close(channel[1]);
    int result = EXIT_SUCCESS;
    unsigned char buffer[256];
    ssize_t count;
    while ((count = read(channel[0], buffer, sizeof buffer)) != 0) {
        if (count == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            result = EXIT_FAILURE;
            break;
        }

        for (ssize_t i = 0; i < count; ++i) {
            buffer[i] = (unsigned char)toupper(buffer[i]);
        }
        if (fwrite(buffer, 1, (size_t)count, stdout) != (size_t)count) {
            perror("fwrite");
            result = EXIT_FAILURE;
            break;
        }
    }
    close(channel[0]);

    if (fflush(stdout) == EOF) {
        perror("fflush");
        result = EXIT_FAILURE;
    }

    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);

    if (waited == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }
    return result;
}
