# Round Robin Racing Game

## Project Description

Round Robin Racing Game is a C programming project that simulates a car racing system using the Round Robin Scheduling Algorithm.

Each car is represented by its own thread. A scheduler (the main thread) gives every car a turn that lasts one Time Quantum (in milliseconds), in a fixed cyclic order.

## Project Objectives

- Understand the Round Robin Scheduling Algorithm.
- Apply process scheduling concepts to a racing simulation.
- Use C programming concepts such as structures, functions, and arrays.
- Explore multithreading using POSIX Threads (Pthreads).
- Apply synchronization techniques to coordinate multiple threads safely.
- Prevent race conditions and avoid busy waiting.

## Current Features

### Car Structure and Initialization 

- Initialize six different cars.
- Store each car's ID, name, position, speed, and status.
- Display car information.
- Allow the user to enter a Time Quantum (in milliseconds).
- Validate the Time Quantum input, rejecting zero, negative, and non-numeric values.

### Car Threads

- Create one thread for each car.
- Each car blocks until the scheduler grants it a turn.
- During its turn, a car moves according to:

  `position += speed * (quantum / 1000.0)`

- A car that reaches the finish line is marked `FINISHED` and gets no further turns.
- Each car's status changes between `WAITING`, `RUNNING`, and `FINISHED`.

### Round-Robin Scheduler 

- The main thread acts as the scheduler.
- Turns follow a fixed cyclic order (car 1 to car 6, then repeat).
- Each car runs for one time quantum, then yields.
- Finished cars are skipped in later cycles.
- Prints the cycle number and turn number for every turn.
- Announces the winner when the first car reaches the finish line.
- Continues until all cars finish, then releases all car threads.

### Race Display and Results (Member 5)

- `display.c` and `display.h` hold everything printed while the race runs and at the end.
- `displayTurn()` prints the cycle number, the turn number, the car that just ran, and one row per car with a progress bar, its position and its status.
- `displayWinner()` announces the first car that reaches the finish line.
- `displayFinishingOrder()` prints the numbered finishing order.
- `displayFinalResults()` prints the finishing order, the winner and how many cars finished.
- These functions only read the shared data. The scheduler calls them while it already holds `race.mutex`, and `main` calls the final one after all threads are joined, so the module never takes a lock itself.

### Synchronization 

- Use a mutex (`pthread_mutex_t`) to protect shared race data from concurrent access.
- Use two condition variables to coordinate the scheduler and car threads:
  - `turnCond`: Notifies waiting car threads when the scheduler assigns a turn.
  - `doneCond`: Notifies the scheduler when the currently selected car completes its turn.
- Use `pthread_cond_wait()` to block threads until their execution conditions are satisfied, avoiding busy waiting.
- Use `pthread_cond_broadcast()` to notify all waiting car threads when a turn is assigned or when the race ends.
- Use `pthread_cond_signal()` to notify the scheduler that the current car has completed its turn.
- Use shared synchronization variables such as `currentTurn`, `turnDone`, and `raceOver` to coordinate execution.
- Use `while` loops with condition variables to recheck waiting conditions and handle spurious wakeups.
- Set the race termination flag and wake up waiting threads when all cars finish.
- Use `pthread_join()` to ensure all car threads terminate before synchronization resources are destroyed.
- Destroy the mutex and condition variables after the threads finish execution.

## Technologies Used

- Programming Language: C
- Library: POSIX Threads (Pthreads)
- Synchronization: Mutex Locks and Condition Variables
- Version Control: Git & GitHub

## Project Structure

```text
Round-Robin-Racing-Game/
├── src/
│   ├── main.c        # Entry point: setup, creates threads, runs the scheduler
│   ├── car.c         # Car initialization, display, Time Quantum input, car threads
│   ├── car.h         # Car structure, race state, constants, and function declarations
│   ├── scheduler.c   # Round Robin scheduler (runScheduler)
│   ├── scheduler.h   # Scheduler declaration
│   ├── display.c     # Live race display, winner announcement, finishing order (Member 5)
│   └── display.h     # Display module declarations
├── bonus/        # Optional bonus version: weather thread, boost zones, random events
├── docs/         # Course report (PDF and DOCX) and the presentation
├── screenshots/  # Terminal screenshots of the tests
├── tests/        # Test scripts used to check the runs (check_run.py, tsan_control.c)
├── logs/         # Captured run logs and build output for every test
├── TESTING-EVIDENCE.md  # The six integration test cases, with captured output (Member 6)
└── README.md
```

## How It Works

1. `main` initializes the cars and reads the Time Quantum (ms).
2. The program initializes the shared race state, mutex, and condition variables.
3. One thread is created per car. Each thread waits until the scheduler grants it a turn.
4. `runScheduler()` loops over the cars in order. For each car that has not finished, it updates `currentTurn`, notifies the waiting threads, and waits until the selected car completes its turn.
5. The selected car moves according to its speed and the Time Quantum, updates its status, and notifies the scheduler when its turn is complete.
6. The scheduler skips finished cars and continues until all cars reach the finish line.
7. When the race ends, the scheduler sets `raceOver` and wakes up any waiting car threads.
8. `main` joins the car threads and destroys the synchronization resources.
9. While the scheduler holds the lock, `displayTurn()` prints one frame per turn, so a frame always shows a consistent state of all six cars.
10. After the threads are joined, `displayFinalResults()` prints the finishing order, the winner and the number of cars that finished.

**Cycle** = one full pass over the cars.

**Turn** = one car's single time slice.

### Input format

The program reads one number from standard input: the time quantum in milliseconds.

- It must be a positive number. Integers and decimals are both accepted (`500`, `1000`, `12.5`).
- `0`, negative numbers and text are rejected and the program asks again.
- If the input ends before a valid number, the program stops with `Invalid or missing time quantum.`
- To run it without typing, pass the number on one line: `printf '1000\n' | ./racing_game`.

### How the time quantum is used

The quantum is not wall-clock time; the program never sleeps. It sets how far a car travels during its turn:

```c
position += speed * (quantum / 1000.0);
```

At a quantum of 1000 ms, BMW (speed 10) moves 10 units per turn and McLaren (speed 22) moves 22 units. At 250 ms they move 2.5 and 5.5. A larger quantum means fewer turns for the same track, and a whole race still finishes in a few milliseconds. See Known Issues.

## Requirements

- A C compiler with POSIX threads support, such as `gcc`
- A Linux or macOS terminal; on Windows, use WSL
- No external libraries are required

## How to Run

### Compile

```bash
gcc -Wall -Wextra -pthread src/main.c src/car.c src/scheduler.c src/display.c -o racing_game
# or, to pick up every source file in the folder:
gcc -Wall -Wextra -pthread src/*.c -o racing_game
```

### Run

```bash
./racing_game
```

### Example Output (Time Quantum = 1000 ms)

```text
Enter Time Quantum (ms): 1000

================================
      ROUND ROBIN RACING GAME
================================

Number of Cars: 6
Finish Line: 100 units
Time Quantum: 1000 milliseconds

===== Initial Cars Information =====

Car ID: 1
Name: BMW
Position: 0
Speed: 10
Status: Waiting
...

================================
         Race is Ready!
================================

Cycle 1 | Turn  1 | BMW          -> position 10.0
Cycle 1 | Turn  2 | Mercedes     -> position 12.0
Cycle 1 | Turn  3 | Ferrari      -> position 15.0
Cycle 1 | Turn  4 | Lamborghini  -> position 18.0
Cycle 1 | Turn  5 | Porsche      -> position 20.0
Cycle 1 | Turn  6 | McLaren      -> position 22.0
...
Cycle 5 | Turn 29 | Porsche      -> position 100.0
>>> WINNER: Porsche reached the finish line! <<<

...
Finishing order: 5 6 4 3 2 1
```

Porsche wins even though McLaren is faster because both finish during the same cycle, and Porsche is scheduled first in that cycle.

The end of that run, as the program prints it now:

```text
================================
          FINISHING ORDER
================================
1. Car ID: 5  Porsche      position 100.0  Finished
2. Car ID: 6  McLaren      position 100.0  Finished
3. Car ID: 4  Lamborghini  position 100.0  Finished
4. Car ID: 3  Ferrari      position 100.0  Finished
5. Car ID: 2  Mercedes     position 100.0  Finished
6. Car ID: 1  BMW          position 100.0  Finished

Winner: Porsche (Car ID: 5)
Cars finished: 6 / 6

Race program terminated successfully.
```

## Bonus Features

The `bonus/` folder holds an optional version of the program that implements the bonus extensions from the brief: a separate Weather Update Thread, boost zones on the track, and random per-car events. It builds and runs on its own, and the bonus is switched on with `--bonus`.

The main program in `src/` is unchanged, and the test evidence above still applies to it.

## Testing

The six integration cases required by the brief were run on the current `main`, and each one was checked against captured output:

| Test case | Result |
|---|---|
| Normal race, cyclic turn order | Pass |
| Different time quantum (100 to 10000 ms) | Pass |
| A car finishes early and is skipped afterwards | Pass |
| Simultaneous access to shared data | Pass |
| Race termination when the sixth car finishes | Pass |
| Thread cleanup: six threads created and joined | Pass |

The commands, the captured output, the screenshots and the three known issues are in `TESTING-EVIDENCE.md`.

## Known Issues

1. `getTimeQuantum()` in `car.c` loops forever when malformed input reaches the end of the input with no newline, because its clearing loop `while (getchar() != '\n');` never sees a newline. Input typed at the keyboard always ends with a newline and is handled correctly. A one line fix would be `while (!feof(stdin) && getchar() != '\n');`
2. The time quantum is not wall-clock time. Movement is computed instantly from `speed * quantum / 1000`, so the quantum changes the distance covered per turn, not the time a turn takes.
3. Six `-Wmissing-field-initializers` warnings come from `car.c`. The `thread` field is set by `pthread_create()` later, so they are harmless.

## Project Status

### Completed

- [x] Car initialization
- [x] Car information display
- [x] Time Quantum input with validation
- [x] Create one thread for each car
- [x] Allow each car to move only during its assigned turn
- [x] Implement the Round-Robin scheduling algorithm
- [x] Skip finished cars in subsequent rounds
- [x] Declare the winner when a car reaches the finish line
- [x] Protect shared data using mutex synchronization
- [x] Coordinate car threads and the scheduler using condition variables
- [x] Prevent busy waiting during thread synchronization
- [x] Handle race termination and waiting threads safely
- [x] Join car threads before destroying synchronization resources
- [x] Test different Time Quantum values and invalid inputs
- [x] Live race display with progress bars, winner announcement and finishing order
- [x] Integration test of the six required cases, with screenshots

## Team

| **Member** | **Name** | **GitHub** | **Work package** |
|---|---|---|---|
| 1 | *Nour Refaat* | *@NoorRefaat2006* | Car Structure and Initialization |
| 2 | *Salma Walid* | *@SalmaWaleed-28* | Car Threads |
| 3 | *Rahma Ahmed* | *@ra3944944-crypto* | Round-Robin Scheduler |
| 4 | *Heba Mohammed Hamdi* | *@heba-mansour6* | Synchronization |
| 5 | *Yomna Ayman* | *@yomna-0* | Race Display and Results |
| 6 | *Malak Mahmoud* | *@malakmahmoud0006-cell* | Testing and Integration |
