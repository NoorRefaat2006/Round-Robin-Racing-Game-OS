
#include <stdio.h>
#include <string.h>

#include "car.h"
#include "scheduler.h"
#include "display.h"
#include "bonus.h"

/* Read the command line. The only option is --bonus, which switches the
 * optional bonus features on. Returns BONUS_ON or BONUS_OFF, and -1 when
 * the command line is not understood. With no arguments the program runs
 * exactly as it did before the bonus existed. */
static int parseBonusOption(int argc, char *argv[]) {

    int enabled = BONUS_OFF;

    for (int i = 1; i < argc; i++) {

        if (strcmp(argv[i], "--bonus") == 0)
            enabled = BONUS_ON;
        else
            return -1;
    }

    return enabled;
}

int main(int argc, char *argv[]) {

    Car cars[NUMBER_OF_CARS];

    /* The optional bonus features are off unless --bonus is given */
    int bonus = parseBonusOption(argc, argv);

    if (bonus < 0) {

        fprintf(stderr, "Usage: %s [--bonus]\n", argv[0]);
        fprintf(stderr, "  --bonus   add the optional bonus features: "
                        "weather, boost zones, random events\n");
        return 1;
    }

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

    /* Only printed when the bonus was asked for, so the default run is
     * unchanged */
    if (bonus == BONUS_ON)
        printf("Bonus Features: ON (weather, boost zones, random events)\n");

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

    /* Switch the optional bonus features on or off (off by default) */
    bonusInit(bonus);

    /* Create car threads */
    int createdCount = createCarThreads(cars);

    /* Run scheduler only if all car threads were created */
    if (createdCount == NUMBER_OF_CARS) {

        /* Start the Weather Update Thread (bonus only) */
        bonusStartWeather();

        runScheduler(cars);

    } else {

        printf("\nRace cancelled because not all threads were created.\n");
    }

    /* Wait for successfully created threads */
    joinCarThreads(cars, createdCount);

    /* Stop and join the Weather Update Thread (bonus only) */
    bonusJoinWeather();

    /* Display finishing order, winner and results summary */
    displayFinalResults(cars);

    /* Destroy synchronization objects */
    destroyRaceState();

    printf("\nRace program terminated successfully.\n");

    return 0;
}
