
/* ============================================================
 * bonus.h
 * Optional bonus features (extra credit)
 *
 * Part of the Round Robin Racing Game.
 *
 * The bonus adds three things on top of the required project:
 *   1. A separate Weather Update Thread that changes the weather
 *      between Clear, Rain and Fog and so changes how far every
 *      car moves per turn.
 *   2. Boost zones on the track: a car inside one moves further
 *      for the limited stretch the zone covers.
 *   3. Random individual events per car: a turbo boost, or a
 *      breakdown that makes the car lose its turn.
 *
 * The bonus is OPT-IN. It is off unless the program is started
 * with --bonus, and when it is off every bonus function returns
 * immediately, so the default race behaves exactly as before.
 *
 * LOCKING RULE
 * ------------
 * bonusTurnFactor() is called by a car thread during its turn and
 * bonusTurnTick() is called by the scheduler after each turn, both
 * while they already hold race.mutex. The Weather Update Thread
 * takes race.mutex itself and waits on race.weatherCond, so the
 * bonus follows the same mutex + condition-variable discipline as
 * the rest of the project and never busy waits.
 * ============================================================ */

#ifndef BONUS_H
#define BONUS_H

#include "car.h"

/* Weather states, in the order the weather thread cycles through them */
typedef enum {
    WEATHER_CLEAR = 0,
    WEATHER_RAIN,
    WEATHER_FOG,
    WEATHER_STATE_COUNT
} Weather;

/* Values for the "enabled" argument of bonusInit() */
#define BONUS_OFF 0
#define BONUS_ON  1

/* Switch the bonus on or off and reset its state. Called once from main
 * after initRaceState(), before any thread is created. */
void bonusInit(int enabled);

/* Start the Weather Update Thread. Does nothing when the bonus is off. */
void bonusStartWeather(void);

/* Wake the Weather Update Thread if it is still waiting and join it.
 * Called from main after the car threads have been joined. */
void bonusJoinWeather(void);

/* Hand one completed turn to the Weather Update Thread and wait until it
 * has counted it. Called by the scheduler with race.mutex held. Does
 * nothing when the bonus is off. */
void bonusTurnTick(void);

/* Distance multiplier for one car's turn: weather x boost zone x random
 * event. Returns 1.0 and changes nothing when the bonus is off. Sets
 * *lostTurn to 1 when a breakdown makes the car lose this turn. Called
 * by the car thread during its turn with race.mutex held. */
double bonusTurnFactor(Car *car, int *lostTurn);

/* Readable name of a weather state */
const char *bonusWeatherName(Weather weather);

#endif /* BONUS_H */
