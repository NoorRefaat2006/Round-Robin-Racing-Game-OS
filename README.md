#  Round Robin Racing Game

##  Project Description

Round Robin Racing Game is a C programming project that simulates a car racing system using the Round Robin Scheduling Algorithm.

The project represents each car as a process that takes turns running according to a specific Time Quantum (in milliseconds).



## Project Objectives

- Understand the Round Robin Scheduling Algorithm.
- Apply process scheduling concepts to a racing simulation.
- Use C programming concepts such as structures, functions, and arrays.
- Explore multithreading using POSIX Threads (Pthreads).


##  Current Features

- Initialize six different cars.
- Store each car's ID, name, position, speed, and status.
- Display car information.
- Allow the user to enter a Time Quantum.
- Validate the Time Quantum input.



## Technologies Used

- Programming Language: C
- Library: POSIX Threads (Pthreads)
- Version Control: Git & GitHub



##  Project Structure

Round-Robin-Racing-Game/
```txt
├── main.c # Entry point and race configuration output
├── car.c # Car initialization, display functions, and Time Quantum input
├── car.h # Car structure, status definitions, constants, and function declarations
└── README.md
```

##  How to Run

### Compile

```bash
gcc main.c car.c -o racing_game -lpthread

Run
./racing_game
Example Output
Enter Time Quantum (ms): 50

================================
      ROUND ROBIN RACING GAME
================================

Number of Cars: 6
Finish Line: 100 units
Time Quantum: 50 milliseconds

===== Initial Cars Information =====

Car ID: 1
Name: BMW
Position: 0
Speed: 10
Status: Waiting
...

```
##  Project Status
Currently under development.

## Completed
• ☑︎ Car initialization
• ☑︎ Car information display
• ☑︎ Time Quantum input with validation

## In Progress / Planned
• ☐︎ Create one thread for each car.
• ☐︎ Implement the Round-Robin scheduling algorithm.
• ☐︎ Allow each car to move only during its assigned turn.
• ☐︎ Update car positions and statuses during the race.
• ☐︎ Protect shared data using a mutex.
• ☐︎ Coordinate car threads using synchronization mechanisms.
• ☐︎ Skip finished cars in subsequent rounds.
• ☐︎ Declare the winner when a car reaches the finish line.
• ☐︎ Display the finishing order and final positions.
• ☐︎ Join all threads and release synchronization resources.
• ☐︎ Test the program according to the required test cases.

##  Team
1. Noor Refaat 24100656
2. Salma Walid 24100562
3. Rahma Ahmed 24100542
4. Heba Mohamed 24100660
5. yomna Ayman 24100670
6. Malak Mahmoud 24100643



