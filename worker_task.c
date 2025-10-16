#include <stdio.h>
#include <unistd.h>

int main() {
    while (1) {
        printf("[Worker] Running task... PID=%d\n", getpid());
        fflush(stdout);
        sleep(2);
    }
    return 0;
}
