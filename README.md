# Round-Robin-Racing-Game-OS

# 🏎️ Round Robin Racing Game

## 📌 Project Description

Round Robin Racing Game is a C programming project that simulates a car racing system using the Round Robin Scheduling Algorithm.

The project represents each car as a process that takes turns running according to a specific Time Quantum (in milliseconds).

—

## 🎯 Project Objectives

- Understand the Round Robin Scheduling Algorithm.
- Apply process scheduling concepts to a racing simulation.
- Use C programming concepts such as structures, functions, and arrays.
- Explore multithreading using POSIX Threads (Pthreads).

—

## 🚗 Current Features

- Initialize six different cars.
- Store each car's ID, name, position, speed, and status.
- Display car information.
- Allow the user to enter a Time Quantum.
- Validate the Time Quantum input.

—

## 🛠️ Technologies Used

- Programming Language: C
- Library: POSIX Threads (Pthreads)
- Version Control: Git & GitHub

—

## 📂 Project Structure

Round-Robin-Racing-Game/
│
├── main.c # Entry point and race configuration output
├── car.c # Car initialization, display functions, and Time Quantum input
├── car.h # Car structure, status definitions, constants, and function declarations
└── README.md
—

## ⚙️ How to Run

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

👥 Team Collaboration
This project is developed collaboratively using GitHub.

Contribution workflow:
1. Create a new branch for your feature: git checkout -b feature/your-feature-name
2. Commit your changes with a clear message.
3. Push your branch and open a Pull Request.
4. Wait for a teammate to review before merging.

📌 Project Status
🚧 Currently under development.

Completed
• ☑︎ Car initialization
• ☑︎ Car information display
• ☑︎ Time Quantum input with validation

In Progress / Planned
• ☐︎ Implement the race loop (Round Robin scheduling)
• ☐︎ Run each car in its own thread using Pthreads
• ☐︎ Update position and status during the race
• ☐︎ Protect shared data with a mutex
• ☐︎ Declare the winner when a car reaches the finish line
• ☐︎ Show the final ranking

👤 Team
• Add your team member names here

📄 License
Add a license here (for example, MIT) or remove this section if not needed.
