#include <stdio.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t k = 0;
volatile sig_atomic_t done = 0;

void handler(int sig)
{
    if (sig == SIGINT) {
        k++;
        write(STDOUT_FILENO, "\a", 1);
    } else {
        done = 1;
    }
}

int main(void)
{
    if (signal(SIGINT, handler) == SIG_ERR ||
        signal(SIGQUIT, handler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    while (!done) {
        sleep(1);
    }

    printf("\nЗвуковой сигнал прозвучал %d раз.\n", (int)k);
    return 0;
}