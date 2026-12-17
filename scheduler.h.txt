#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "car.h"

/*
 * Member 3: Round-Robin Scheduler (runs in the main thread).
 * Blocks until every car has finished, then tells all car threads to exit.
 * Call it after createCarThreads() and before joinCarThreads().
 */
void runScheduler(Car cars[]);

#endif
