# Round Robin Racing Game

## Project Description

Round Robin Racing Game is a C programming project that simulates a car racing system using the Round Robin Scheduling Algorithm.

Each car is represented by its own thread. A scheduler (the main thread) gives every car a turn that lasts one Time Quantum (in milliseconds), in a fixed cyclic order.

## Project Objectives

- Understand the Round Robin Scheduling Algorithm.
- Apply process scheduling concepts to a racing simulation.
- Use C programming concepts such as structures, functions, and arrays.
- Explore multithreading using POSIX Threads (Pthreads).

## Current Features

### Car Structure and Initialization (Member 1)

- Initialize six different cars.
- Store each car's ID, name, position, speed, and status.
- Display car information.
- Allow the user to enter a Time Quantum (in milliseconds).
- Validate the Time Quantum input.

### Car Threads (Member 2)

- Create one thread for each car.
- Each car blocks until the scheduler grants it a turn.
- During its turn a car moves: `position += speed * (quantum / 1000)`.
- A car that reaches the finish line is marked `FINISHED` and gets no further turns.
- Each car's status changes between `WAITING`, `RUNNING`, and `FINISHED`.

### Round-Robin Scheduler (Member 3)

- The main thread acts as the scheduler.
- Turns follow a fixed cyclic order (car 1 to car 6, then repeat).
- Each car runs for one time quantum, then yields.
- Finished cars are skipped in later cycles.
- Prints the cycle number and turn number for every turn.
- Announces the winner when the first car reaches the finish line.
- Continues until all cars finish, then releases all car threads.

## Technologies Used

- Programming Language: C
- Library: POSIX Threads (Pthreads)
- Version Control: Git & GitHub

## Project Structure

```
Round-Robin-Racing-Game/
├── main.c        # Entry point: setup, creates threads, runs the scheduler
├── car.c         # Car initialization, display, Time Quantum input, car threads
├── car.h         # Car structure, race state, constants, and function declarations
├── scheduler.c   # Round Robin scheduler (runScheduler)
├── scheduler.h   # Scheduler declaration
└── README.md
```

## How It Works

1. `main` initializes the cars and reads the Time Quantum (ms).
2. One thread is created per car. Each thread waits until it is its turn.
3. `runScheduler()` loops over the cars in order. For each car that has not finished it grants a turn, waits until the car completes it, and prints the result.
4. When all cars have finished, the scheduler releases the threads and `main` joins them.

**Cycle** = one full pass over the cars. **Turn** = one car's single time slice.

## How to Run

### Compile

```bash
gcc main.c car.c scheduler.c -o racing_game -lpthread
```

### Run

```bash
./racing_game
```

### Example Output (Time Quantum = 1000 ms)

```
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

Porsche wins even though McLaren is faster because both finish in cycle 5 and Porsche comes first in the cyclic order.

## Project Status

Currently under development.

### Completed

- [x] Car initialization
- [x] Car information display
- [x] Time Quantum input with validation
- [x] Create one thread for each car
- [x] Allow each car to move only during its assigned turn
- [x] Implement the Round-Robin scheduling algorithm
- [x] Skip finished cars in subsequent rounds
- [x] Declare the winner when a car reaches the finish line

##  Team

|Member|Name|GitHub|Work package|
|-|-|-|-|
|1|*Noor Refaat*|*@NoorRefaat2006*| Car Stractuer and Initialization|
|2|*Salma Waleed*|*@SalmaWaleed-28*| Car Threads|
|3|*Rahma Ahmed*|*@ra3944944-crypto*| Round-Robin Scheduler|
|4|*Heba Mohammed*|*@heba-mansour6*| Synchronization|
|5|*Yomna Ayman*|*@yomna-0*| Race Display and Results|
|6|*Malak Mahmoud*|*@malakmahmoud0006-cell*| Testing and Integration|
