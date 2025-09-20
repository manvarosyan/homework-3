#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
	pid_t c1, c2;

	c1 = fork();

	if (c1 < 0) {
		perror("fork failed for child 1");
		return 1;
	}
	else if (c1 == 0) {
		printf("Child 1 PID: %d ,(parent = %d) \n", getpid(), getppid());
		sleep(5);
		exit(42);
	}

	c2 = fork();
	if (c2 < 0) {
		perror("fork failed for c2");
		return 1;
	}
	else if (c2 == 0) {
		printf("Child 2 PID : %d ,(parent = %d) \n", getpid(), getppid());
		exit(7);
	}
	printf("Parent PID: %d created child 1 = %d and child 2 = %d\n", getpid(), c1, c2);

	int status2;
	pid_t w2 = waitpid(c2, &status2, 0);
	if (w2 == -1) {
		perror("waitpid for c2 failed");
    	} else {
		if (WIFEXITED(status2)) {
			printf("[Parent] child 2 (PID=%d) exited normally with status=%d\n",
                   w2, WEXITSTATUS(status2));
		} else if (WIFSIGNALED(status2)) {
			printf("[Parent] child 2 (PID=%d) terminated by signal=%d\n",
                   w2, WTERMSIG(status2));
		} else {
			printf("[Parent] child 2 (PID=%d) ended abnormally (status=%d)\n",
                   w2, status2);
                }
	}

         int status1;
         pid_t w1 = wait(&status1);
         if (w1 == -1) {
             perror("wait for remaining child failed");
         } else {
               if (WIFEXITED(status1)) {
                    printf("[Parent] Remaining child (PID=%d) exited normally with status=%d\n",
                    w1, WEXITSTATUS(status1));
               } else if (WIFSIGNALED(status1)) {
                    printf("[Parent] Remaining child (PID=%d) terminated by signal=%d\n",
                   w1, WTERMSIG(status1));
               } else {
                    printf("[Parent] Remaining child (PID=%d) ended abnormally (status=%d)\n",
                   w1, status1);
        }
    }

    return 0;
}



