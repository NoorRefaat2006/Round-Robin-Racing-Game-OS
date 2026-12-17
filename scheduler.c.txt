#include <stdio.h>
#include "car.h"
#include "scheduler.h"

void runScheduler(Car cars[]) {
    int turn = 0;
    int cycle = 0;

    while (1) {
        pthread_mutex_lock(&race.mutex);
        int allDone = (race.finishCount == NUMBER_OF_CARS);
        pthread_mutex_unlock(&race.mutex);
        if (allDone) break;

        cycle++;   /* one full pass over the cyclic order */

        for (int i = 0; i < NUMBER_OF_CARS; i++) {
            pthread_mutex_lock(&race.mutex);

            /* Finished cars are skipped in later cycles */
            if (cars[i].status == FINISHED) {
                pthread_mutex_unlock(&race.mutex);
                continue;
            }

            turn++;

            /* 1) Grant the turn and wake the car threads */
            race.turnDone = 0;
            race.currentTurn = i;
            pthread_cond_broadcast(&race.turnCond);

            /* 2) Block (no busy waiting) until the car ends its turn */
            while (!race.turnDone)
                pthread_cond_wait(&race.doneCond, &race.mutex);

            /* 3) Log the turn; announce the winner on the first finish */
            printf("Cycle %d | Turn %2d | %-12s -> position %.1f\n",
                   cycle, turn, cars[i].name, cars[i].position);
            if (cars[i].status == FINISHED && race.finishCount == 1)
                printf(">>> WINNER: %s reached the finish line! <<<\n",
                       cars[i].name);

            pthread_mutex_unlock(&race.mutex);
        }
    }

    /* Race over: release every car thread so join succeeds */
    pthread_mutex_lock(&race.mutex);
    race.raceOver = 1;
    pthread_cond_broadcast(&race.turnCond);
    pthread_mutex_unlock(&race.mutex);
}
