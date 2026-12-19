
/* ============================================================
 * bonus.c
 * Optional bonus features (extra credit)
 *
 * Part of the Round Robin Racing Game.
 *
 * What this module does:
 *   1. weatherThread()   - a separate thread that changes the
 *                          weather between Clear, Rain and Fog
 *                          every WEATHER_CHANGE_EVERY turns, which
 *                          changes how far each car moves.
 *   2. bonusTurnTick()   - the scheduler's side of the handshake:
 *                          it hands one completed turn to the
 *                          weather thread and waits until the
 *                          weather thread has counted it.
 *   3. bonusTurnFactor() - the distance multiplier for one car's
 *                          turn: weather x boost zone x random
 *                          event.
 *
 * Everything here is inactive until main calls bonusInit(BONUS_ON),
 * which only happens when the program is started with --bonus. With
 * the bonus off the module never prints and never changes a car, so
 * the default race stays exactly the race the project had before.
 *
 * SYNCHRONIZATION
 * ---------------
 * The bonus uses the same pattern as the scheduler and the cars:
 * the one mutex (race.mutex) plus two condition variables of its own.
 *   race.weatherCond    - scheduler -> weather thread: a turn has
 *                         just been completed, count it.
 *   race.weatherAckCond - weather thread -> scheduler: the turn has
 *                         been counted, continue.
 * Both sides wait in a while loop, so spurious wakeups are handled,
 * and neither side spins.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "car.h"
#include "bonus.h"

/* ================= WEATHER ================= */

/* Turns between two weather changes. Six turns is one full lap of the
 * round-robin order, so the weather changes once per cycle. */
#define WEATHER_CHANGE_EVERY 6

/* Readable names, indexed by the Weather enum */
static const char *WEATHER_NAMES[WEATHER_STATE_COUNT] = {
    "Clear",
    "Rain",
    "Fog"
};

/* How far a car moves in each weather, as a fraction of its normal
 * distance: clear roads are normal, rain costs grip, fog costs more. */
static const double WEATHER_MULTIPLIER[WEATHER_STATE_COUNT] = {
    1.00,   /* Clear */
    0.70,   /* Rain  */
    0.50    /* Fog   */
};

const char *bonusWeatherName(Weather weather) {

    if ((int)weather < 0 || weather >= WEATHER_STATE_COUNT)
        return "Unknown";

    return WEATHER_NAMES[weather];
}

/* ================= BOOST ZONES ================= */

/* A boost zone is a stretch of the track. A car whose position is inside
 * the stretch moves faster, so the boost lasts only while the car is
 * inside that limited stretch. */
typedef struct {
    double start;
    double end;
    double multiplier;
} BoostZone;

static const BoostZone BOOST_ZONES[] = {
    { 30.0, 45.0, 1.50 },
    { 70.0, 85.0, 1.50 }
};

#define BOOST_ZONE_COUNT ((int)(sizeof(BOOST_ZONES) / sizeof(BOOST_ZONES[0])))

/* ================= RANDOM EVENTS ================= */

#define TURBO_CHANCE       10   /* percent chance of a turbo boost per turn */
#define BREAKDOWN_CHANCE   10   /* percent chance of a breakdown per turn   */
#define TURBO_MULTIPLIER   1.80

/* One random state per car. Each car's state is only touched by that car's
 * own thread, always under race.mutex. The seeds are fixed so a bonus race
 * repeats exactly from run to run and can be checked. */
static unsigned int eventSeed[NUMBER_OF_CARS];

/* 1 while a car is inside a boost zone, so entering it is printed once */
static int insideBoostZone[NUMBER_OF_CARS];

/* ================= WEATHER THREAD STATE ================= */

static pthread_t weatherThreadId;
static int weatherThreadStarted = 0;
static int turnsSinceWeatherChange = 0;

/* ================= SETUP ================= */

void bonusInit(int enabled) {

    race.bonusEnabled = (enabled == BONUS_ON) ? 1 : 0;
    race.weather = (int)WEATHER_CLEAR;
    race.weatherTurnTick = 0;

    weatherThreadStarted = 0;
    turnsSinceWeatherChange = 0;

    for (int i = 0; i < NUMBER_OF_CARS; i++) {

        /* A different, fixed seed per car: car 1 -> 1000, car 2 -> 8919, ... */
        eventSeed[i] = 1000u + (unsigned int)i * 7919u;
        insideBoostZone[i] = 0;
    }
}

/* ================= WEATHER THREAD ================= */

/* The Weather Update Thread: waits for the scheduler to report a completed
 * turn, counts the turns, and every WEATHER_CHANGE_EVERY turns moves the
 * weather on to the next state. */
static void *weatherThread(void *arg) {

    (void)arg;

    pthread_mutex_lock(&race.mutex);

    while (1) {

        /* Wait until the scheduler reports a completed turn */
        while (!race.weatherTurnTick && !race.raceOver) {
            pthread_cond_wait(&race.weatherCond, &race.mutex);
        }

        /* Exit when the race is over */
        if (race.raceOver)
            break;

        turnsSinceWeatherChange++;

        if (turnsSinceWeatherChange >= WEATHER_CHANGE_EVERY) {

            turnsSinceWeatherChange = 0;

            /* Clear -> Rain -> Fog -> Clear */
            race.weather = (race.weather + 1) % (int)WEATHER_STATE_COUNT;

            printf("\n>>> WEATHER UPDATE: %s (cars move x%.2f) <<<\n",
                   bonusWeatherName((Weather)race.weather),
                   WEATHER_MULTIPLIER[race.weather]);

            /* Notify the car threads. Each car reads the weather inside its
             * own turn, so this broadcast only makes the waiting cars
             * recheck their condition; it never lets one of them move. */
            pthread_cond_broadcast(&race.turnCond);
        }

        /* Hand the turn back to the scheduler */
        race.weatherTurnTick = 0;
        pthread_cond_signal(&race.weatherAckCond);
    }

    pthread_mutex_unlock(&race.mutex);

    return NULL;
}

void bonusStartWeather(void) {

    int result;

    if (!race.bonusEnabled)
        return;

    result = pthread_create(&weatherThreadId, NULL, weatherThread, NULL);

    if (result != 0) {

        printf("\nError creating the weather thread: %s\n",
               strerror(result));

        /* Without the weather thread the handshake would wait forever, so
         * the scheduler stops handing turns over. The boost zones and the
         * random events still work. */
        return;
    }

    weatherThreadStarted = 1;
}

void bonusJoinWeather(void) {

    if (!weatherThreadStarted)
        return;

    /* Wake the weather thread so it can see raceOver and exit */
    pthread_mutex_lock(&race.mutex);

    pthread_cond_broadcast(&race.weatherCond);

    pthread_mutex_unlock(&race.mutex);

    pthread_join(weatherThreadId, NULL);

    weatherThreadStarted = 0;
}

/* ================= SCHEDULER SIDE OF THE HANDSHAKE ================= */

void bonusTurnTick(void) {

    if (!race.bonusEnabled || !weatherThreadStarted)
        return;

    /* Called with race.mutex held */
    race.weatherTurnTick = 1;

    pthread_cond_signal(&race.weatherCond);

    /* Wait until the weather thread has counted this turn */
    while (race.weatherTurnTick) {
        pthread_cond_wait(&race.weatherAckCond, &race.mutex);
    }
}

/* ================= CAR SIDE: THE TURN MULTIPLIER ================= */

double bonusTurnFactor(Car *car, int *lostTurn) {

    double factor = 1.0;
    int index = car->id - 1;
    int zone = -1;
    int roll;

    *lostTurn = 0;

    /* The default race keeps the original calculation */
    if (!race.bonusEnabled)
        return 1.0;

    /* 1. Weather */
    factor *= WEATHER_MULTIPLIER[race.weather];

    /* 2. Boost zone: only while the car is inside the stretch */
    for (int i = 0; i < BOOST_ZONE_COUNT; i++) {

        if (car->position >= BOOST_ZONES[i].start &&
            car->position < BOOST_ZONES[i].end) {

            zone = i;
            break;
        }
    }

    if (zone >= 0) {

        factor *= BOOST_ZONES[zone].multiplier;

        if (!insideBoostZone[index]) {

            insideBoostZone[index] = 1;

            printf("    [boost zone] %s entered the boost zone "
                   "at %.0f-%.0f (x%.2f)\n",
                   car->name,
                   BOOST_ZONES[zone].start,
                   BOOST_ZONES[zone].end,
                   BOOST_ZONES[zone].multiplier);
        }

    } else {

        insideBoostZone[index] = 0;
    }

    /* 3. A random event for this car on this turn */
    roll = (int)(rand_r(&eventSeed[index]) % 100);

    if (roll < TURBO_CHANCE) {

        factor *= TURBO_MULTIPLIER;

        printf("    [event] %s gets a turbo boost this turn (x%.2f)\n",
               car->name, TURBO_MULTIPLIER);

    } else if (roll < TURBO_CHANCE + BREAKDOWN_CHANCE) {

        *lostTurn = 1;
        car->status = BLOCKED;

        printf("    [event] %s breaks down and loses this turn\n",
               car->name);
    }

    return factor;
}
