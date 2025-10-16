#include "job_controller.h"


pid_t worker_pid = -1;

void start_worker() {
    if (worker_pid == -1) {
        worker_pid = fork();

        if (worker_pid == 0) {
            execl("./src/worker_task", "worker_task", NULL);
            perror("execl failed");
            exit(1);
        } else if (worker_pid > 0) {
            printf("[Controller] Worker started with PID: %d\n", worker_pid);
        } else {
            perror("fork failed");
        }
    } else {
        printf("[Controller] Worker already running.\n");
    }
}

void stop_worker() {
    if (worker_pid > 0) {
        printf("[Controller] Stopping worker (PID=%d)...\n", worker_pid);
        kill(worker_pid, SIGSTOP);
    }
}

void restart_worker() {
    if (worker_pid > 0) {
        printf("[Controller] Restarting worker (PID=%d)...\n", worker_pid);
        kill(worker_pid, SIGCONT);
    }
}

void cleanup() {
    if (worker_pid > 0) {
        printf("[Controller] Cleaning up worker (PID=%d)...\n", worker_pid);
        kill(worker_pid, SIGTERM);
        waitpid(worker_pid, NULL, 0);
    }
    printf("[Controller] Exiting gracefully.\n");
    exit(0);
}

void signal_handler(int sig) {
    switch (sig) {
        case SIGINT:
            printf("\n[Signal] SIGINT received -> Stop worker\n");
            stop_worker();
            break;
        case SIGHUP:
            printf("\n[Signal] SIGHUP received -> Restart worker\n");
            restart_worker();
            break;
        case SIGTERM:
            printf("\n[Signal] SIGTERM received -> Cleanup and exit\n");
            cleanup();
            break;
        default:
            printf("\n[Signal] Unknown signal: %d\n", sig);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGHUP, signal_handler);
    signal(SIGTERM, signal_handler);

    printf("[Controller] Signal-based Job Controller started (PID=%d)\n", getpid());
    start_worker();

    // Wait for signals indefinitely
    while (1) {
        pause();
    }

    return 0;
}
