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

#endif