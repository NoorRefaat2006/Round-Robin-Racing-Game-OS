
#ifndef CAR_H
#define CAR_H

#include <pthread.h>

#define NUMBER_OF_CARS 6
#define FINISH_LINE 100.0
#define MAX_NAME 30

typedef enum {
    WAITING,
    RUNNING,
    FINISHED,
    BLOCKED
} CarStatus;

typedef struct {
    int id;
    char name[MAX_NAME];
    double position;
    double speed;
    CarStatus status;
    pthread_t thread;
} Car;

void initializeCars(Car cars[]);
void displayCars(Car cars[]);
double getTimeQuantum();

/* Shared race state used by the scheduler and car threads */
typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t turnCond;
    pthread_cond_t doneCond;

    int currentTurn;
    int turnDone;
    int raceOver;

    double quantum;

    int finishCount;
    int finishOrder[NUMBER_OF_CARS];
} RaceState;

extern RaceState race;

/* Synchronization functions */
int initRaceState(double quantum);
void destroyRaceState(void);

int createCarThreads(Car cars[]);
void joinCarThreads(Car cars[], int createdCount);

void *carThread(void *arg);

#endif
