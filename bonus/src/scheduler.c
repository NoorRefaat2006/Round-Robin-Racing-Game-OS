
#include <stdio.h>
#include "car.h"
#include "scheduler.h"
#include "display.h"
#include "bonus.h"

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

            displayTurn(cycle, turn, cars, i);

            if (cars[i].status == FINISHED &&
                race.finishCount == 1) {

                displayWinner(cars);
            }

            /* Optional bonus: hand this turn to the Weather Update Thread.
             * The scheduling order above is untouched; the call returns at
             * once while the bonus is off. */
            bonusTurnTick();

            pthread_mutex_unlock(&race.mutex);
        }
    }

    /* Stop all remaining threads */
    pthread_mutex_lock(&race.mutex);

    race.raceOver = 1;

    pthread_cond_broadcast(&race.turnCond);

    pthread_mutex_unlock(&race.mutex);
}
