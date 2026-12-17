
#include <stdio.h>
#include <string.h>

#include "car.h"
#include "scheduler.h"

int main() {

    Car cars[NUMBER_OF_CARS];

    /* Initialize all cars */
    initializeCars(cars);

    /* Get time quantum */
    double quantum = getTimeQuantum();

    if (quantum <= 0) {
        printf("\nInvalid or missing time quantum.\n");
        return 1;
    }

    /* Display race configuration */
    printf("\n================================\n");
    printf("      ROUND ROBIN RACING GAME\n");
    printf("================================\n");

    printf("\nNumber of Cars: %d\n", NUMBER_OF_CARS);
    printf("Finish Line: %.0f units\n", FINISH_LINE);
    printf("Time Quantum: %.2f milliseconds\n", quantum);

    /* Display initial car information */
    printf("\n===== Initial Cars Information =====\n");

    displayCars(cars);

    printf("\n================================\n");
    printf("         Race is Ready!\n");
    printf("================================\n");

    /* Initialize synchronization objects */
    int result = initRaceState(quantum);

    if (result != 0) {

        printf("\nSynchronization initialization failed: %s\n",
               strerror(result));

        return 1;
    }

    /* Create car threads */
    int createdCount = createCarThreads(cars);

    /* Run scheduler only if all car threads were created */
    if (createdCount == NUMBER_OF_CARS) {

        runScheduler(cars);

    } else {

        printf("\nRace cancelled because not all threads were created.\n");
    }

    /* Wait for successfully created threads */
    joinCarThreads(cars, createdCount);

    /* Display finishing order */
    printf("\n================================\n");
    printf("          FINISHING ORDER\n");
    printf("================================\n");

    if (race.finishCount == 0) {

        printf("No cars finished the race.\n");

    } else {

        for (int i = 0; i < race.finishCount; i++) {

            printf("%d. Car ID: %d\n",
                   i + 1,
                   race.finishOrder[i]);
        }
    }

    /* Destroy synchronization objects */
    destroyRaceState();

    printf("\nRace program terminated successfully.\n");

    return 0;
}
