#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

static void report_status(pid_t pid, int status, const char *label) {
    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        printf("[%s] PID=%d exited normally with status=%d -> %s\n",
               label, pid, code, (code == 0) ? "OK" : "ERROR");
    } else if (WIFSIGNALED(status)) {
        printf("[%s] PID=%d terminated by signal %d -> ERROR\n",
               label, pid, WTERMSIG(status));
    } else if (WIFSTOPPED(status)) {
        printf("[%s] PID=%d stopped by signal %d (unexpected)\n",
               label, pid, WSTOPSIG(status));
    } else {
        printf("[%s] PID=%d ended with unknown status=0x%x\n",
               label, pid, status);
    }
}

int main(void) {
    pid_t c1 = fork();
    if (c1 < 0) {
        perror("fork failed for child1");
        return 1;
    } else if (c1 == 0) {
        printf("[Child 1] PID=%d parent=%d\n", getpid(), getppid());
        exit(0);
    }

    pid_t c2 = fork();
    if (c2 < 0) {
        perror("fork failed for child2");
        return 1;
    } else if (c2 == 0) {
        printf("[Child 2] PID=%d parent=%d\n", getpid(), getppid());
        exit(3);
    }

    printf("[Parent] PID=%d created Child1=%d and Child2=%d\n",
           getpid(), c1, c2);

    int st1 = 0, st2 = 0;

    pid_t w1 = waitpid(c1, &st1, 0);
    if (w1 == -1) {
        perror("waitpid child1");
    } else {
        report_status(w1, st1, "Parent");
    }

    pid_t w2 = waitpid(c2, &st2, 0);
    if (w2 == -1) {
        perror("waitpid child2");
    } else {
        report_status(w2, st2, "Parent");
    }

    return 0;
}
