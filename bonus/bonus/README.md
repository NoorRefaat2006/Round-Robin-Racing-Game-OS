# Bonus Features

An optional version of the Round-Robin Racing Game that implements the bonus
features described in the project brief.

This folder is deliberately separate from `../src`. The main project is
unchanged, and all the test evidence recorded for it still applies.

## What the bonus adds

- A separate Weather Update Thread that runs next to the car threads and
  changes the weather between clear, rain and fog. Weather multiplies how far
  every car moves in its turn.
- Boost zones: two stretches of the track where a car moves faster while it is
  inside them.
- Random individual events per car: a short turbo, or a temporary breakdown
  that makes the car lose a turn.

The round-robin scheduling logic is untouched. Same cyclic order, same skipping
of finished cars, same stop condition.

## Build and run

    gcc -Wall -Wextra -pthread src/*.c -o racing_game

With the bonus on:

    ./racing_game --bonus

Without the flag the program behaves exactly like the main project, and
produces the same output.

## Requirements

- A C compiler with POSIX threads support, such as `gcc`
- A Linux or macOS terminal; on Windows, use WSL
