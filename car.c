#include <stdio.h>
#include <unistd.h>
#include "car.h"

// Initialize the six cars
void initializeCars(Car cars[]) {

cars[0] = (Car){1, "BMW", 0, 10, WAITING};
cars[1] = (Car){2, "Mercedes", 0, 12, WAITING};
cars[2] = (Car){3, "Ferrari", 0, 15, WAITING};
cars[3] = (Car){4, "Lamborghini", 0, 18, WAITING};
cars[4] = (Car){5, "Porsche", 0, 20, WAITING};
cars[5] = (Car){6, "McLaren", 0, 22, WAITING};
}

// Convert car status into readable text
const char* getStatusName(CarStatus status) {
switch (status) {
case WAITING:  return "Waiting";
case RUNNING:  return "Running";
case FINISHED: return "Finished";
case BLOCKED:  return "Blocked";
default:       return "Unknown";
}
}

// Display car information
void displayCars(Car cars[]) {

for (int i = 0; i < NUMBER_OF_CARS; i++) {

    printf("\nCar ID: %d", cars[i].id);
    printf("\nName: %s", cars[i].name);
    printf("\nPosition: %.0f", cars[i].position);
    printf("\nSpeed: %.0f", cars[i].speed);
    printf("\nStatus: %s\n",
           getStatusName(cars[i].status));
}
}

// Get time quantum from the user
double getTimeQuantum() {

double quantum;

printf("\nEnter Time Quantum (ms): ");

while (scanf("%lf", &quantum) != 1 || quantum <= 0) {

    printf("Invalid input! Enter a positive number: ");

    // Clear invalid input
    while (getchar() != '\n');

}

return quantum;
}

/* ================= TASK 2: Car Threads ================= */

/* Set to 1 to really sleep for one quantum during each turn */
#define SIMULATE_REAL_TIME 0

RaceState race;

void initRaceState(double quantum) {
    pthread_mutex_init(&race.mutex, NULL);
    pthread_cond_init(&race.turnCond, NULL);
    pthread_cond_init(&race.doneCond, NULL);
    race.currentTurn = -1;
    race.turnDone = 0;
    race.raceOver = 0;
    race.quantum = quantum;
    race.finishCount = 0;
}

void destroyRaceState(void) {
    pthread_mutex_destroy(&race.mutex);
    pthread_cond_destroy(&race.turnCond);
    pthread_cond_destroy(&race.doneCond);
}

/*
 * Car thread: blocks (no busy waiting) until the scheduler sets
 * race.currentTurn to this car's index and broadcasts turnCond.
 * Movement rule: distance = speed (units/sec) * quantum (ms) / 1000
 */
void *carThread(void *arg) {
    Car *car = (Car *)arg;
    int idx = car->id - 1;

    pthread_mutex_lock(&race.mutex);

    while (1) {
        /* Wait for my turn or for the end of the race */
        while (race.currentTurn != idx && !race.raceOver)
            pthread_cond_wait(&race.turnCond, &race.mutex);

        if (race.raceOver)
            break;

        /* My turn: only now may I update my position */
        car->status = RUNNING;

#if SIMULATE_REAL_TIME
        pthread_mutex_unlock(&race.mutex);
        usleep((useconds_t)(race.quantum * 1000));
        pthread_mutex_lock(&race.mutex);
#endif

        car->position += car->speed * (race.quantum / 1000.0);

        if (car->position >= FINISH_LINE) {
            car->position = FINISH_LINE;
            car->status = FINISHED;
            race.finishOrder[race.finishCount++] = car->id;
        } else {
            car->status = WAITING;
        }

        /* Tell the scheduler my turn is complete */
        race.turnDone = 1;
        race.currentTurn = -1;
        pthread_cond_signal(&race.doneCond);

        if (car->status == FINISHED)
            break;              /* finished cars never get another turn */
    }

    pthread_mutex_unlock(&race.mutex);
    return NULL;
}

void createCarThreads(Car cars[]) {
    for (int i = 0; i < NUMBER_OF_CARS; i++)
        pthread_create(&cars[i].thread, NULL, carThread, &cars[i]);
}

void joinCarThreads(Car cars[]) {
    for (int i = 0; i < NUMBER_OF_CARS; i++)
        pthread_join(cars[i].thread, NULL);
}
