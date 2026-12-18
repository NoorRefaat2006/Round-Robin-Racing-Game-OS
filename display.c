/* ============================================================
 * display.c
 * Race Display and Results  (Member 5)
 *
 * Part of the Round Robin Racing Game.
 *
 * What this module does:
 *   1. displayTurn()           - live display: after every turn it
 *                                shows the state of all six cars.
 *   2. displayWinner()         - announces the winner the moment the
 *                                first car crosses the finish line.
 *   3. displayFinishingOrder() - the numbered finishing order.
 *   4. displayFinalResults()   - finishing order + winner + summary.
 *
 * It only READS the shared data (cars[] and race). It never changes
 * a car, a position or a status, and it never takes a lock: the
 * scheduler already holds race.mutex when it calls these functions.
 * ============================================================ */

#include <stdio.h>

#include "car.h"
#include "display.h"

/* getStatusName() is defined in car.c. It is declared here instead of
 * in car.h so that this module does not change another member's file. */
extern const char *getStatusName(CarStatus status);

#define TRACK_WIDTH 20   /* characters used to draw one car's progress bar */

/* Build a text progress bar for one car: [====>              ] */
static void buildProgressBar(double position, char bar[]) {

    double fraction = position / FINISH_LINE;
    int filled;

    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;

    /* Round down, so the bar only reaches the end of the track when the
     * car is really on the finish line */
    filled = (int)(fraction * TRACK_WIDTH);

    for (int i = 0; i < TRACK_WIDTH; i++)
        bar[i] = (i < filled) ? '=' : ' ';

    bar[TRACK_WIDTH] = '\0';

    if (position >= FINISH_LINE)
        bar[TRACK_WIDTH - 1] = '#';   /* car is on the finish line */
    else if (filled > 0)
        bar[filled - 1] = '>';        /* nose of the car */
}

/* Find a car by its ID. Returns NULL if the ID is not found. */
static Car *findCarById(Car cars[], int id) {

    for (int i = 0; i < NUMBER_OF_CARS; i++) {

        if (cars[i].id == id)
            return &cars[i];
    }

    return NULL;
}

/* ---------- 1. Live race display ---------- */

void displayTurn(int cycle, int turn, Car cars[], int activeIndex) {

    char bar[TRACK_WIDTH + 1];

    /* Title for the live progress section, printed once */
    if (turn == 1)
        printf("\n===== Live Race Progress =====\n");

    /* Same turn line the program already printed */
    printf("Cycle %d | Turn %3d | %-12s -> position %.1f\n",
           cycle, turn,
           cars[activeIndex].name,
           cars[activeIndex].position);

    /* State of every car after this turn */
    printf("    %3s  %-12s %-22s %8s   %s\n",
           "ID", "Car", "Progress", "Position", "Status");

    for (int i = 0; i < NUMBER_OF_CARS; i++) {

        buildProgressBar(cars[i].position, bar);

        printf("  %c %3d  %-12s [%s] %8.1f   %s\n",
               (i == activeIndex) ? '>' : ' ',
               cars[i].id,
               cars[i].name,
               bar,
               cars[i].position,
               getStatusName(cars[i].status));
    }

    printf("\n");
}

/* ---------- 2. Winner ---------- */

void displayWinner(Car cars[]) {

    Car *winner;

    if (race.finishCount < 1)
        return;

    /* The first car in the finish order is the winner */
    winner = findCarById(cars, race.finishOrder[0]);

    printf("\n>>> WINNER: %s reached the finish line! <<<\n",
           (winner != NULL) ? winner->name : "Unknown car");

    printf("The remaining cars keep racing until all of them finish.\n");
}

/* ---------- 3. Finishing order ---------- */

void displayFinishingOrder(Car cars[]) {

    printf("\n================================\n");
    printf("          FINISHING ORDER\n");
    printf("================================\n");

    if (race.finishCount == 0) {

        printf("No cars finished the race.\n");
        return;
    }

    for (int i = 0; i < race.finishCount; i++) {

        int id = race.finishOrder[i];
        Car *car = findCarById(cars, id);

        if (car == NULL) {

            printf("%d. Car ID: %d\n", i + 1, id);

        } else {

            printf("%d. Car ID: %d  %-12s position %.1f  %s\n",
                   i + 1,
                   car->id,
                   car->name,
                   car->position,
                   getStatusName(car->status));
        }
    }
}

/* ---------- 4. Final results ---------- */

void displayFinalResults(Car cars[]) {

    displayFinishingOrder(cars);

    if (race.finishCount > 0) {

        Car *winner = findCarById(cars, race.finishOrder[0]);

        printf("\nWinner: %s (Car ID: %d)\n",
               (winner != NULL) ? winner->name : "Unknown car",
               race.finishOrder[0]);

        printf("Cars finished: %d / %d\n",
               race.finishCount, NUMBER_OF_CARS);
    }
}
