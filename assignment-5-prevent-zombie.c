#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t c1 = fork();
    if (c1 < 0) {
        perror("fork failed");
        return 1;
    } else if (c1 == 0) {
        printf("[Child] PID=%d exiting now\n", getpid());
        exit(0);
    } else {
        int status = 0;
        pid_t w = wait(&status);
        if (w == -1) {
            perror("wait failed");
            return 1;
        }
        if (WIFEXITED(status)) {
            printf("[Parent] Reaped child PID=%d, exit status=%d\n", w, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("[Parent] Reaped child PID=%d, terminated by signal=%d\n", w, WTERMSIG(status));
        }
        sleep(5);
    }
    return 0;
}

