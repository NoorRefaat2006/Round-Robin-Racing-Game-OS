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


/* ================= TASK 2: Car Threads (additions only) ================= */

/* Shared race state. Every field is protected by race.mutex. */
typedef struct {
    pthread_mutex_t mutex;     /* protects ALL shared data below + cars[] */
    pthread_cond_t  turnCond;  /* scheduler -> cars: "a turn has started" */
    pthread_cond_t  doneCond;  /* car -> scheduler: "my turn is complete" */
    int    currentTurn;        /* index (0..5) of car allowed to move, -1 = none */
    int    turnDone;           /* 1 when the active car finished its turn */
    int    raceOver;           /* 1 tells all car threads to exit */
    double quantum;            /* time quantum in milliseconds */
    int    finishCount;        /* how many cars have finished */
    int    finishOrder[NUMBER_OF_CARS]; /* car IDs in finishing order */
} RaceState;

extern RaceState race;

void  initRaceState(double quantum);   /* init mutex, cond vars, state */
void  destroyRaceState(void);          /* destroy mutex, cond vars     */
void  createCarThreads(Car cars[]);    /* one thread per car           */
void  joinCarThreads(Car cars[]);      /* join all car threads         */
void *carThread(void *arg);            /* thread function (arg = Car*) */

#endif