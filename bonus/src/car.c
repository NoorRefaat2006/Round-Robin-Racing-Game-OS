
#include <stdio.h>
#include <string.h>
#include "car.h"
#include "bonus.h"

/* Initialize the six cars */
void initializeCars(Car cars[]) {

    cars[0] = (Car){1, "BMW", 0, 10, WAITING};
    cars[1] = (Car){2, "Mercedes", 0, 12, WAITING};
    cars[2] = (Car){3, "Ferrari", 0, 15, WAITING};
    cars[3] = (Car){4, "Lamborghini", 0, 18, WAITING};
    cars[4] = (Car){5, "Porsche", 0, 20, WAITING};
    cars[5] = (Car){6, "McLaren", 0, 22, WAITING};
}

/* Convert car status into readable text */
const char* getStatusName(CarStatus status) {

    switch (status) {
        case WAITING:  return "Waiting";
        case RUNNING:  return "Running";
        case FINISHED: return "Finished";
        case BLOCKED:  return "Blocked";
        default:       return "Unknown";
    }
}

/* Display car information */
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

/* Get time quantum from the user */
double getTimeQuantum() {

    double quantum;

    printf("\nEnter Time Quantum (ms): ");

    while (1) {

        if (scanf("%lf", &quantum) == 1 && quantum > 0)
            return quantum;

        if (feof(stdin))
            return -1.0;

        printf("Invalid input! Enter a positive number: ");

        while (getchar() != '\n');
    }
}

/* ================= SYNCHRONIZATION ================= */

RaceState race;

/* Initialize mutex, condition variables and shared state */
int initRaceState(double quantum) {

    int result;

    result = pthread_mutex_init(&race.mutex, NULL);

    if (result != 0)
        return result;

    result = pthread_cond_init(&race.turnCond, NULL);

    if (result != 0) {
        pthread_mutex_destroy(&race.mutex);
        return result;
    }

    result = pthread_cond_init(&race.doneCond, NULL);

    if (result != 0) {
        pthread_cond_destroy(&race.turnCond);
        pthread_mutex_destroy(&race.mutex);
        return result;
    }

    /* Bonus only: the two condition variables of the weather handshake */
    result = pthread_cond_init(&race.weatherCond, NULL);

    if (result != 0) {
        pthread_cond_destroy(&race.doneCond);
        pthread_cond_destroy(&race.turnCond);
        pthread_mutex_destroy(&race.mutex);
        return result;
    }

    result = pthread_cond_init(&race.weatherAckCond, NULL);

    if (result != 0) {
        pthread_cond_destroy(&race.weatherCond);
        pthread_cond_destroy(&race.doneCond);
        pthread_cond_destroy(&race.turnCond);
        pthread_mutex_destroy(&race.mutex);
        return result;
    }

    race.currentTurn = -1;
    race.turnDone = 0;
    race.raceOver = 0;
    race.quantum = quantum;
    race.finishCount = 0;

    for (int i = 0; i < NUMBER_OF_CARS; i++)
        race.finishOrder[i] = 0;

    /* The optional bonus features are off until main switches them on */
    race.bonusEnabled = 0;
    race.weatherTurnTick = 0;
    race.weather = 0;

    return 0;
}

/* Destroy synchronization objects */
void destroyRaceState(void) {

    pthread_cond_destroy(&race.weatherAckCond);
    pthread_cond_destroy(&race.weatherCond);
    pthread_cond_destroy(&race.doneCond);
    pthread_cond_destroy(&race.turnCond);
    pthread_mutex_destroy(&race.mutex);
}

/* Car thread function */
void *carThread(void *arg) {

    Car *car = (Car *)arg;

    int idx = car->id - 1;

    pthread_mutex_lock(&race.mutex);

    while (1) {

        /* Wait until the scheduler gives this car its turn */
        while (race.currentTurn != idx && !race.raceOver) {

            pthread_cond_wait(&race.turnCond, &race.mutex);
        }

        /* Exit if the race is over */
        if (race.raceOver)
            break;

        /* Start moving */
        car->status = RUNNING;

        /* Optional bonus: the weather, a boost zone or a random event can
         * change how far this car moves this turn. The factor is exactly
         * 1.0 while the bonus is off, so the default race is unchanged. */
        int lostTurn = 0;
        double factor = bonusTurnFactor(car, &lostTurn);

        /* A breakdown costs the car this turn: it does not move at all.
         * Checked before the movement line, so lostTurn actually stops it. */
        if (!lostTurn) {

            /* Calculate movement using the time quantum */
            car->position += car->speed * (race.quantum / 1000.0) * factor;
        }

        /* Check if the car reached the finish line */
        if (car->position >= FINISH_LINE) {

            car->position = FINISH_LINE;
            car->status = FINISHED;

            race.finishOrder[race.finishCount] = car->id;
            race.finishCount++;

        } else if (!lostTurn) {

            car->status = WAITING;
        }

        /* Notify the scheduler that this turn is complete */
        race.turnDone = 1;
        race.currentTurn = -1;

        pthread_cond_signal(&race.doneCond);

        /* Finished cars do not receive another turn */
        if (car->status == FINISHED)
            break;
    }

    pthread_mutex_unlock(&race.mutex);

    return NULL;
}

/* Create one thread for each car */
int createCarThreads(Car cars[]) {

    int createdCount = 0;
    int result;

    for (int i = 0; i < NUMBER_OF_CARS; i++) {

        result = pthread_create(
            &cars[i].thread,
            NULL,
            carThread,
            &cars[i]
        );

        if (result != 0) {

            printf("\nError creating thread for %s: %s\n",
                   cars[i].name, strerror(result));

            /* Stop the race safely */
            pthread_mutex_lock(&race.mutex);

            race.raceOver = 1;

            pthread_cond_broadcast(&race.turnCond);

            pthread_mutex_unlock(&race.mutex);

            break;
        }

        createdCount++;
    }

    return createdCount;
}

/* Wait for all successfully created threads */
void joinCarThreads(Car cars[], int createdCount) {

    for (int i = 0; i < createdCount; i++) {

        pthread_join(cars[i].thread, NULL);
    }
}
