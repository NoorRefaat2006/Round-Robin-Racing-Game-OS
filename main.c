#include <stdio.h>
#include "car.h"

int main() {

// Create an array of six cars
Car cars[NUMBER_OF_CARS];

// Initialize all cars
initializeCars(cars);

// Get time quantum from the user
double quantum = getTimeQuantum();

// Display race configuration
printf("\n================================\n");
printf("      ROUND ROBIN RACING GAME\n");
printf("================================\n");

printf("\nNumber of Cars: %d\n", NUMBER_OF_CARS);
printf("Finish Line: %.0f units\n", FINISH_LINE);
printf("Time Quantum: %.0f milliseconds\n", quantum);

// Display initial cars information
printf("\n===== Initial Cars Information =====\n");

displayCars(cars);

printf("\n================================\n");
printf("         Race is Ready!\n");
printf("================================\n");

/* ---- Task 2: create synchronization objects and car threads ---- */
initRaceState(quantum);
createCarThreads(cars);

/* ===== TEMPORARY test scheduler (Member 3 will replace this) ===== */
int turn = 0;
while (1) {
    pthread_mutex_lock(&race.mutex);
    if (race.finishCount == NUMBER_OF_CARS) {
        race.raceOver = 1;
        pthread_cond_broadcast(&race.turnCond);
        pthread_mutex_unlock(&race.mutex);
        break;
    }
    for (int i = 0; i < NUMBER_OF_CARS; i++) {
        if (cars[i].status == FINISHED) continue;
        turn++;
        race.turnDone = 0;
        race.currentTurn = i;
        pthread_cond_broadcast(&race.turnCond);
        while (!race.turnDone)
            pthread_cond_wait(&race.doneCond, &race.mutex);
        printf("Turn %2d | %-12s -> position %.1f\n",
               turn, cars[i].name, cars[i].position);
    }
    pthread_mutex_unlock(&race.mutex);
}
/* ===== end of temporary scheduler ===== */

joinCarThreads(cars);
printf("\nFinishing order: ");
for (int i = 0; i < race.finishCount; i++)
    printf("%d ", race.finishOrder[i]);
printf("\n");
destroyRaceState();

return 0;
}