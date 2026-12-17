
#include <stdio.h>
#include "car.h"
#include "scheduler.h"

void runScheduler(Car cars[]) {

    int turn = 0;
    int cycle = 0;

    while (1) {

        pthread_mutex_lock(&race.mutex);

        if (race.finishCount == NUMBER_OF_CARS) {
            pthread_mutex_unlock(&race.mutex);
            break;
        }

        pthread_mutex_unlock(&race.mutex);

        cycle++;

        for (int i = 0; i < NUMBER_OF_CARS; i++) {

            pthread_mutex_lock(&race.mutex);

            /* Skip finished cars */
            if (cars[i].status == FINISHED) {
                pthread_mutex_unlock(&race.mutex);
                continue;
            }

            turn++;

            race.turnDone = 0;
            race.currentTurn = i;

            pthread_cond_broadcast(&race.turnCond);

            /* Wait for the active car to finish its turn */
            while (!race.turnDone) {
                pthread_cond_wait(&race.doneCond, &race.mutex);
            }

            printf("Cycle %d | Turn %3d | %-12s -> position %.1f\n",
                   cycle, turn, cars[i].name, cars[i].position);

            if (cars[i].status == FINISHED &&
                race.finishCount == 1) {

                printf("\n>>> WINNER: %s reached the finish line! <<<\n",
                       cars[i].name);
            }

            pthread_mutex_unlock(&race.mutex);
        }
    }

    /* Stop all remaining threads */
    pthread_mutex_lock(&race.mutex);

    race.raceOver = 1;

    pthread_cond_broadcast(&race.turnCond);

    pthread_mutex_unlock(&race.mutex);
}
