#include <stdio.h>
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