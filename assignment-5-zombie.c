#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t c1 = fork();
    if (c1 < 0) {
        perror("fork failed");
        return 1;
    } else if (c1 == 0) {
        printf("[Child] PID=%d exiting\n", getpid());
        exit(0);
    } else {
        printf("[Parent] PID=%d created child PID=%d and is sleeping\n", getpid(), c1);
        sleep(30);
        printf("[Parent] Woke up, exiting without reaping child.\n");
    }
    return 0;
}
