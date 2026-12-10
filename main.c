#include <stdio.h>
#include "car.h"

int main() {

// Create an array of six cars
Car cars[NUMBER_OF_CARS];

// Initialize all cars
initializeCars(cars);

// Get time quantum from the user
double quantum = getTimeQuantum();

// Display race configuration
printf("\n================================\n");
printf("      ROUND ROBIN RACING GAME\n");
printf("================================\n");

printf("\nNumber of Cars: %d\n", NUMBER_OF_CARS);
printf("Finish Line: %.0f units\n", FINISH_LINE);
printf("Time Quantum: %.0f milliseconds\n", quantum);

// Display initial cars information
printf("\n===== Initial Cars Information =====\n");

displayCars(cars);

printf("\n================================\n");
printf("         Race is Ready!\n");
printf("================================\n");

return 0;
}