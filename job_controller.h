#ifndef JOB_CONTROLLER_H
#define JOB_CONTROLLER_H

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

void start_worker();
void stop_worker();
void restart_worker();
void cleanup();

#endif
