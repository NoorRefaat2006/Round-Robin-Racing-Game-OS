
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

    /* Optional bonus: the Weather Update Thread handshake (see bonus.h) */
    pthread_cond_t weatherCond;
    pthread_cond_t weatherAckCond;

    int currentTurn;
    int turnDone;
    int raceOver;

    double quantum;

    int finishCount;
    int finishOrder[NUMBER_OF_CARS];

    /* Optional bonus state. All three stay zero while the bonus is off. */
    int bonusEnabled;     /* BONUS_ON or BONUS_OFF, set by bonusInit()   */
    int weatherTurnTick;  /* 1 while the weather thread owes a turn tick */
    int weather;          /* current Weather value, see bonus.h          */
} RaceState;

extern RaceState race;

/* Synchronization functions */
int initRaceState(double quantum);
void destroyRaceState(void);

int createCarThreads(Car cars[]);
void joinCarThreads(Car cars[], int createdCount);

void *carThread(void *arg);

#endif
