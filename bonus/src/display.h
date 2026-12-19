/* ============================================================
 * display.h
 * Race Display and Results  (Member 5)
 *
 * Part of the Round Robin Racing Game.
 * Declares the functions that show the race while it runs and
 * that print the winner and the finishing order at the end.
 *
 * LOCKING RULE
 * ------------
 * These functions take no lock of their own. The scheduler calls
 * them while it already holds race.mutex, so the cars and the
 * shared race state cannot change while a frame is printed.
 * Calling them from somewhere that does not hold race.mutex is
 * only safe when no car thread is running (for example at the end
 * of main, after joinCarThreads()).
 * ============================================================ */

#ifndef DISPLAY_H
#define DISPLAY_H

#include "car.h"

/* Live race display: prints the current turn and the state of
 * every car after that turn.
 *   cycle       - cycle number reported by the scheduler
 *   turn        - turn number reported by the scheduler
 *   cars        - the six cars
 *   activeIndex - index in cars[] of the car that just ran */
void displayTurn(int cycle, int turn, Car cars[], int activeIndex);

/* Winner announcement, printed once, as soon as the first car
 * reaches the finish line. Does nothing if no car has finished. */
void displayWinner(Car cars[]);

/* Prints the FINISHING ORDER block from race.finishOrder. */
void displayFinishingOrder(Car cars[]);

/* Final results: finishing order, the winner and how many cars
 * finished. Called once from main after all threads are joined. */
void displayFinalResults(Car cars[]);

#endif /* DISPLAY_H */
