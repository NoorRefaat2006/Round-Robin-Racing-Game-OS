# Testing and Integration (Member 6)

Round Robin Racing Game, Operating Systems course project.

| Item | Value |
|---|---|
| Repository | https://github.com/NoorRefaat2006/Round-Robin-Racing-Game-OS |
| Branch tested | `main` |
| Commit tested | `10ccc60f11b57fd5b3b75593920ed4f5c2d59cb8` ("Add display module (Member 5)") |
| Date of the test session | 18 December 2026 |
| Build | `gcc -Wall -Wextra -pthread src/main.c src/car.c src/scheduler.c src/display.c -o racing_game` |
| Compiler | gcc 11.4.0, 64-bit Linux |
| Result | All six required cases pass. Two known issues documented in section 6, neither blocks the build or the run. |

Everything below was run on the commit above. Each section gives the command, the output
that command produced, and the verdict.

The evidence was captured on commit `10ccc60`; the build paths below reflect the current
`src/` layout, after the source files were moved out of the repository root.

---

## 1. Build

```
$ gcc -Wall -Wextra -pthread src/main.c src/car.c src/scheduler.c src/display.c -o racing_game 2> build_warnings.txt; echo "build exit code: $?"
build exit code: 0
$ echo -n "warnings: "; grep -c "warning:" build_warnings.txt; echo -n "errors: "; grep -c "error:" build_warnings.txt
warnings: 6
errors: 0
```

The six warnings are all the same one, from `car.c`: `missing initializer for field 'thread' of
'Car'`. The `thread` field is filled in later by `pthread_create()`, so the warning is harmless.
No errors, and the binary is produced.

---

## 2. Summary of the six test cases

| # | Test case | What it checks | Result |
|---|---|---|---|
| 1 | Normal race | Turns follow the fixed cyclic order 1 to 6, cycle counter advances, every car moves by `speed * quantum / 1000` | Pass |
| 2 | Different time quantum | Changing the quantum changes the distance per turn, the number of turns and the finishing order | Pass |
| 3 | A car finishes early | A car that reaches the finish line is skipped in all later cycles and takes no further turn | Pass |
| 4 | Simultaneous access | Shared positions and race status are only read and written under `race.mutex`; no data races, no lost updates | Pass |
| 5 | Race termination | The scheduler stops when the sixth car finishes, wakes the remaining threads and the program exits normally | Pass |
| 6 | Thread cleanup | Six threads are created, all six are joined, synchronization objects are destroyed after the joins | Pass |

Seven quanta (100, 250, 500, 1000, 2000, 5000, 10000 ms) were run and checked. Every one of them
passed the same automated check (section 4.2), so the results below are not a single lucky run.

---

## 3. Test cases in detail

### Case 1. Normal race: cyclic turn order

Command:

```
$ printf '1000\n' | ./racing_game
```

The cars are BMW (speed 10), Mercedes (12), Ferrari (15), Lamborghini (18), Porsche (20) and
McLaren (22). With a quantum of 1000 ms each car moves `speed * 1.0` per turn, so BMW moves 10
units, McLaren 22.

Real output, first cycle:

```
===== Live Race Progress =====
Cycle 1 | Turn   1 | BMW          -> position 10.0
     ID  Car          Progress               Position   Status
  >   1  BMW          [=>                  ]     10.0   Waiting
      2  Mercedes     [                    ]      0.0   Waiting
      ...
Cycle 1 | Turn   2 | Mercedes     -> position 12.0
Cycle 1 | Turn   3 | Ferrari      -> position 15.0
Cycle 1 | Turn   4 | Lamborghini  -> position 18.0
Cycle 1 | Turn   5 | Porsche      -> position 20.0
Cycle 1 | Turn   6 | McLaren      -> position 22.0
Cycle 2 | Turn   7 | BMW          -> position 20.0
Cycle 2 | Turn   8 | Mercedes     -> position 24.0
```

Real output, end of the race:

```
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
```

The run took 42 turns over 10 cycles. Turns per car: BMW 10, Mercedes 9, Ferrari 7,
Lamborghini 6, Porsche 5, McLaren 5.

**Verdict: pass.** Turn numbers run 1 to 42 with no gaps. Inside every cycle the car IDs ascend
1 to 6, so the order is strictly cyclic. Every position increase equals `speed * quantum / 1000`.
Porsche wins even though McLaren is faster, because both reach 100 in cycle 5 and Porsche is
scheduled earlier in that cycle. This is correct round-robin behaviour, not a bug.

Screenshots: `01_normal_race_cycle1.png`, `02_winner_moment.png`, `03_final_results.png`.

### Case 2. Different time quantum

Command (once per quantum):

```
$ printf '2000\n' | ./racing_game
```

Measured results, all from real runs:

| quantum (ms) | turns | cycles | BMW step per turn | McLaren step per turn | finishing order | winner |
|---|---|---|---|---|---|---|
| 100 | 403 | 100 | 1.0 | 2.2 | McLaren -> Porsche -> Lamborghini -> Ferrari -> Mercedes -> BMW | McLaren |
| 250 | 163 | 40 | 2.5 | 5.5 | McLaren -> Porsche -> Lamborghini -> Ferrari -> Mercedes -> BMW | McLaren |
| 500 | 83 | 20 | 5.0 | 11.0 | Porsche -> McLaren -> Lamborghini -> Ferrari -> Mercedes -> BMW | Porsche |
| 1000 | 42 | 10 | 10.0 | 22.0 | Porsche -> McLaren -> Lamborghini -> Ferrari -> Mercedes -> BMW | Porsche |
| 2000 | 23 | 5 | 20.0 | 44.0 | Lamborghini -> Porsche -> McLaren -> Ferrari -> BMW -> Mercedes | Lamborghini |
| 5000 | 10 | 2 | 50.0 | 100.0 | Porsche -> McLaren -> BMW -> Mercedes -> Ferrari -> Lamborghini | Porsche |
| 10000 | 6 | 1 | 100.0 | 100.0 | BMW -> Mercedes -> Ferrari -> Lamborghini -> Porsche -> McLaren | BMW |

First turn at quantum 2000, for comparison with the 10.0 above:

```
Cycle 1 | Turn   1 | BMW          -> position 20.0
Cycle 1 | Turn   2 | Mercedes     -> position 24.0
```

**Verdict: pass.** The distance per turn scales exactly with the quantum, the number of turns
needed falls as the quantum grows, and the finishing order changes with it. At 10000 ms every
car covers the whole track in its first turn, so the order becomes the scheduling order and the
slowest car (BMW) wins. That follows from the movement formula and is consistent.

Screenshot: `04_quantum_2000.png`.

### Case 3. A car finishes early

At quantum 1000, Porsche reaches the finish line on turn 29 and McLaren on turn 30. From cycle 6
onward both are skipped, and turns 31 to 34 go to BMW, Mercedes, Ferrari and Lamborghini.

```
Cycle 6 | Turn  31 | BMW          -> position 60.0
     ID  Car          Progress               Position   Status
  >   1  BMW          [===========>        ]     60.0   Waiting
      5  Porsche      [===================#]    100.0   Finished
      6  McLaren      [===================#]    100.0   Finished

Cycle 6 | Turn  34 | Lamborghini  -> position 100.0
```

**Verdict: pass.** No car appears in a turn line after the turn on which it finished. The check
ran on all seven quanta. Porsche and McLaren are displayed as `Finished` in the table of every
later turn, and the scheduler's `if (cars[i].status == FINISHED) continue;` keeps them out.

Screenshot: `05_finished_cars_skipped.png`.

### Case 4. Simultaneous access to shared data

The shared data is the array of six cars (position, status) and the race state (`currentTurn`,
`turnDone`, `raceOver`, `quantum`, `finishCount`, `finishOrder`). Six car threads and the
scheduler thread all touch it.

How the code protects it:

* One mutex, `race.mutex`, covers all of it. `carThread()` locks it once at the top, moves the
  car, records the finish, signals `doneCond` and unlocks. The scheduler locks it before it sets
  `currentTurn` and keeps it while it checks statuses, prints the frame and reads `finishCount`.
* Two condition variables carry the handoff, so no thread spins: `turnCond` wakes the cars when a
  turn is assigned, `doneCond` wakes the scheduler when the turn is over.
* `while` loops around `pthread_cond_wait()` guard against spurious wakeups.
* The display functions take no lock of their own. They are only called while the caller already
  holds `race.mutex` (the scheduler), or after all threads are joined (`main`).

Three independent checks:

**a) ThreadSanitizer.** The project was rebuilt with the race detector and run.

```
$ gcc -fsanitize=thread -g -O1 -pthread src/*.c -o racing_game_tsan; echo "build exit code: $?"
build exit code: 0
$ printf '1000\n' | ./racing_game_tsan > tsan_q1000.log 2>&1; echo "exit code: $?"
exit code: 0
$ grep -c "WARNING: ThreadSanitizer" tsan_q1000.log
0
$ printf '250\n' | ./racing_game_tsan > tsan_q250.log 2>&1; echo "exit code: $?"
exit code: 0
$ grep -c "WARNING: ThreadSanitizer" tsan_q250.log
0
```

A control program with a deliberate, unsynchronised counter was built the same way and it does
report a race, which proves the detector was active and not silently disabled:

```
$ gcc -fsanitize=thread -g -O1 -pthread tests/tsan_control.c -o tests/tsan_control
$ ./tests/tsan_control 2>&1 | head -5
==================
WARNING: ThreadSanitizer: data race (pid=5542)
  Read of size 4 at 0x55784ead1014 by thread T2:
    #0 worker tests/tsan_control.c:6 (tsan_control+0x1283)
```

**b) Repeated runs are byte-identical.** If two threads ever raced on a position, some run would
print a different number.

```
$ for i in $(seq 1 200); do printf '1000\n' | ./racing_game | md5sum; done | sort | uniq -c
    200 d0fbd656d8e7053ab83b7dd8641189bd  -
$ for i in $(seq 1 200); do printf '250\n' | ./racing_game | md5sum; done | sort | uniq -c
    200 c69bf75dc148199239688e52a8a25893  -
```

Twelve copies of the program run at the same time, competing for the same cores, also produce one
identical output:

```
$ for i in $(seq 1 12); do (printf '1000\n' | ./racing_game | md5sum) & done | sort | uniq -c
     12 d0fbd656d8e7053ab83b7dd8641189bd  -
```

**c) Invariants hold in every run.** In all seven quanta: no position ever went below its previous
value or above 100.0, every car ended at exactly 100.0, and `finishOrder` was always a permutation
of the six car IDs with no repeats and no gaps.

**Verdict: pass.** No data race reported by the detector, no variation between 412 runs, and the
shared state stayed consistent throughout.

Screenshot: `06_thread_sanitizer.png`.

### Case 5. Race termination

The scheduler's loop begins with:

```c
pthread_mutex_lock(&race.mutex);
if (race.finishCount == NUMBER_OF_CARS) {
    pthread_mutex_unlock(&race.mutex);
    break;
}
pthread_mutex_unlock(&race.mutex);
```

and after the loop it sets `race.raceOver = 1` and broadcasts `turnCond`, so any car still waiting
leaves its wait loop and returns.

All seven quanta were run under a 20 second timeout:

```
quantum 100    -> exit 0, 403 turns, last turn number 403
quantum 250    -> exit 0, 163 turns, last turn number 163
quantum 500    -> exit 0,  83 turns, last turn number  83
quantum 1000   -> exit 0,  42 turns, last turn number  42
quantum 2000   -> exit 0,  23 turns, last turn number  23
quantum 5000   -> exit 0,  10 turns, last turn number  10
quantum 10000  -> exit 0,   6 turns, last turn number   6
```

In each run the number of turn lines equals the turn number on which the last car finished, so the
scheduler stops on the turn the race is decided and schedules nothing after it. Every run ends
with:

```
Winner: <name> (Car ID: <n>)
Cars finished: 6 / 6

Race program terminated successfully.
```

**Verdict: pass.** No run hung, every run exited with status 0, and the process ended only after
the sixth car finished.

### Case 6. Thread cleanup

`main` creates the threads, runs the scheduler, joins, prints the results and only then destroys
the synchronization objects:

```c
int createdCount = createCarThreads(cars);
if (createdCount == NUMBER_OF_CARS) runScheduler(cars);
joinCarThreads(cars, createdCount);
displayFinalResults(cars);
destroyRaceState();
```

`joinCarThreads()` calls `pthread_join()` on each of the `createdCount` threads, so the main
thread waits for all six before it returns.

Observed with `strace`, which shows the system calls of the process and of every thread it
creates:

```
$ printf '1000\n' > input.txt
$ strace -f -e trace=clone,clone3,exit,exit_group -o strace.log ./racing_game < input.txt > /dev/null; echo "run exit code: $?"
run exit code: 0
$ echo -n "threads created by the program: "; grep -c "CLONE_THREAD" strace.log
threads created by the program: 6
$ echo "every exit call, in order (6 car threads, then the main thread):"
every exit call, in order (6 car threads, then the main thread):
$ grep -E "^[0-9]+ +(exit|exit_group)" strace.log
5370  exit(0)                           = ?
5371  exit(0)                           = ?
5369  exit(0)                           = ?
5368  exit(0)                           = ?
5367  exit(0)                           = ?
5366  exit(0 <unfinished ...>
5365  exit_group(0)                     = ?
```

Six threads are created. All six end with `exit(0)`, each one before the main thread reaches
`exit_group(0)`. The thread sanitizer build also exits 0 with no reports, and `destroyRaceState()`
runs after the joins, so no mutex or condition variable is destroyed while a thread still holds it.

**Verdict: pass.**

Screenshot: `07_thread_cleanup.png`.

---

## 4. Extra checks

### 4.1 Input validation

| Input | Result |
|---|---|
| empty input (EOF at once) | `Invalid or missing time quantum.` exit code 1 |
| `0` | re-prompts, then `Invalid or missing time quantum.` exit code 1 |
| `-5` | re-prompts, then `Invalid or missing time quantum.` exit code 1 |
| `abc` then `1000` | prints `Invalid input!`, then runs the race normally, exit code 0 |
| `1000` with no newline | runs normally, exit code 0 |
| `abc def` with no newline | hangs, killed by the 3 second timeout, exit code 124 (see finding 1) |

Screenshot: `08_invalid_input.png`.

### 4.2 Automated check of a captured run

`tests/check_run.py` reads a captured log and checks thirteen properties of it: consecutive turn
numbers, cyclic car order, cycle numbering, the movement formula, no turn after a car finishes,
the finishing order against the order the cars crossed the line, all six cars finished, positions
at 100.0, winner equals the first finisher, the termination line, and a comparison against an
independent model of the scheduler that predicts the finishing order and the total number of
turns from the quantum alone.

```
$ python3 tests/check_run.py logs/run_q1000.log
PASS  quantum parsed from output  [1000.0]
PASS  turn numbers are consecutive from 1  [count=42]
PASS  cyclic turn order (car ids ascend 1..6 inside each cycle)
PASS  cycles are numbered 1..N with no gaps  [10 cycles]
PASS  position delta per turn == speed * quantum / 1000
PASS  a car that reached the finish line gets no further turn
PASS  finishing order matches the order the cars crossed the line  [crossed=[5, 6, 4, 3, 2, 1] printed=[5, 6, 4, 3, 2, 1]]
PASS  all 6 cars finished  [[5, 6, 4, 3, 2, 1]]
PASS  every finishing row says position 100.0 and Finished
PASS  winner is the first car in the finishing order  [('Porsche', 5)]
PASS  program printed the successful-termination line
PASS  independent model predicts the same finishing order  [model=[5, 6, 4, 3, 2, 1] program=[5, 6, 4, 3, 2, 1]]
PASS  independent model predicts the same number of turns  [model=42 program=42]

turns=42 cycles=10 finishing_order=[5, 6, 4, 3, 2, 1] winner=('Porsche', 5)
turns per car: BMW=10, Mercedes=9, Ferrari=7, Lamborghini=6, Porsche=5, McLaren=5
RESULT: ALL CHECKS PASSED
```

The same thirteen checks pass for quanta 100, 250, 500, 2000, 5000 and 10000.

---

## 5. Files delivered

| File | What it is |
|---|---|
| `TESTING-EVIDENCE.md` | This document |
| `README.md` | Updated README for the repository (extends the existing one) |
| `README-changes.diff` | The exact change made to the README |
| `REPORT-section.md` | Short report text: testing, shared variables, synchronization |
| `screenshots/01_normal_race_cycle1.png` | Race in progress, first cycle, quantum 1000 |
| `screenshots/02_winner_moment.png` | The turn Porsche reaches the finish line and the winner announcement |
| `screenshots/03_final_results.png` | Finishing order, winner, termination line |
| `screenshots/04_quantum_2000.png` | Same first cycle at quantum 2000, larger step per turn |
| `screenshots/05_finished_cars_skipped.png` | Cycle 6: Porsche and McLaren finished and skipped |
| `screenshots/06_thread_sanitizer.png` | ThreadSanitizer run, no data races |
| `screenshots/07_thread_cleanup.png` | Six threads created, all six ended, then the process exits |
| `screenshots/08_invalid_input.png` | Invalid input handling and the hang case |
| `screenshots/09_build.png` | The build |
| `logs/` | Raw captured output of every run quoted above |
| `tests/check_run.py` | The automated checker (Python, not part of the C build) |
| `tests/tsan_control.c` | Control program used to prove the race detector is active |

The screenshots are rendered from the captured terminal transcripts in `logs/` (`session_*.txt`),
so the text in them is the program's own output, not a retyped copy.

---

## 6. Findings (reported, not fixed)

Both findings belong to other members' files, so they were left unchanged. Neither affects the
six test cases.

**1. `getTimeQuantum()` can loop forever on malformed input (car.c, lines 55 to 60).**

After a failed `scanf`, the code clears the rest of the line with

```c
while (getchar() != '\n');
```

If the input ends without a newline and characters are still in the buffer, `getchar()` returns
`EOF` forever and the loop never ends. Reproduced with `printf 'abc def' | timeout 3 ./racing_game`,
which had to be killed after 3 seconds (exit code 124). Input ending in a newline, which is what a
user typing at the keyboard sends, is handled correctly. A one line fix would be
`while (!feof(stdin) && getchar() != '\n');`.

**2. The time quantum is not wall-clock time.**

`position += speed * (quantum / 1000.0)` is computed instantly; the program never sleeps for the
quantum. The quantum therefore sets how far a car moves per turn, not how long a turn takes. A
whole race finishes in milliseconds. This matches the formula in the README and is not a defect
in the scheduler, but the report should not claim that each turn lasts one quantum of real time.

**3. Minor: six `-Wmissing-field-initializers` warnings from `car.c`.** The `thread` field of
`Car` is left out of the initializers in `initializeCars()`; it is filled in by
`pthread_create()` later. Harmless, left as is.

**4. Minor: positions are printed with one decimal.** At quantum 250 a car at 3.75 is displayed as
3.8. Display rounding only; the stored value is exact.

---

## 7. How to reproduce

```bash
# build
gcc -Wall -Wextra -pthread src/main.c src/car.c src/scheduler.c src/display.c -o racing_game

# run with a quantum of 1000 ms
printf '1000\n' | ./racing_game

# capture a log and check it (optional, needs python3)
printf '1000\n' | ./racing_game > logs/run_q1000.log
python3 tests/check_run.py logs/run_q1000.log

# race detector build (optional, needs gcc with -fsanitize=thread)
gcc -fsanitize=thread -g -O1 -pthread src/*.c -o racing_game_tsan
printf '1000\n' | ./racing_game_tsan
```
