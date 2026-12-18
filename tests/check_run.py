#!/usr/bin/env python3
"""Verify one captured run of the Round Robin Racing Game against the
rules the code is supposed to follow. Prints PASS/FAIL lines per check."""
import re, sys

SPEEDS = {1: 10.0, 2: 12.0, 3: 15.0, 4: 18.0, 5: 20.0, 6: 22.0}
NAMES = {1: "BMW", 2: "Mercedes", 3: "Ferrari", 4: "Lamborghini",
         5: "Porsche", 6: "McLaren"}
FINISH = 100.0

TURN_RE = re.compile(r"^Cycle (\d+) \| Turn\s+(\d+) \| (\S+)\s+-> position ([\d.]+)$")
FIN_RE = re.compile(r"^(\d)\. Car ID: (\d)\s+(\S+)\s+position ([\d.]+)\s+(\w+)$")

def parse(path):
    turns, fin, winner, quantum = [], [], None, None
    for line in open(path):
        line = line.rstrip("\n")
        m = re.match(r"^Time Quantum: ([\d.]+) milliseconds", line)
        if m:
            quantum = float(m.group(1))
        m = TURN_RE.match(line)
        if m:
            turns.append((int(m.group(1)), int(m.group(2)), m.group(3),
                          float(m.group(4))))
        m = FIN_RE.match(line)
        if m:
            fin.append((int(m.group(1)), int(m.group(2)), m.group(3),
                        float(m.group(4)), m.group(5)))
        m = re.match(r"^Winner: (\S+) \(Car ID: (\d)\)", line)
        if m:
            winner = (m.group(1), int(m.group(2)))
    return quantum, turns, fin, winner

def model(quantum):
    """Independent model: fixed cyclic order 1..6, skip finished cars,
    position += speed * quantum / 1000, first to reach 100 in the cycle wins."""
    pos = {i: 0.0 for i in SPEEDS}
    order, turns, turn = [], 0, 0
    per_car = {i: 0 for i in SPEEDS}
    while len(order) < 6:
        for i in range(1, 7):
            if i in order:
                continue
            turn += 1
            pos[i] = min(FINISH, pos[i] + SPEEDS[i] * quantum / 1000.0)
            per_car[i] += 1
            if pos[i] >= FINISH:
                order.append(i)
    return order, turn, per_car

def main(path):
    quantum, turns, fin, winner = parse(path)
    fails = 0
    def check(name, ok, detail=""):
        nonlocal fails
        print(("PASS  " if ok else "FAIL  ") + name + (("  [" + detail + "]") if detail else ""))
        if not ok:
            fails += 1

    check("quantum parsed from output", quantum is not None, str(quantum))

    # 1. turn numbers are consecutive 1..N
    nums = [t[1] for t in turns]
    check("turn numbers are consecutive from 1", nums == list(range(1, len(nums) + 1)),
          f"count={len(nums)}")

    # 2. cyclic order: within each cycle the car ids strictly increase,
    #    and a new cycle starts only when the previous pass wrapped around.
    cyc_ok, cyc_detail = True, ""
    seen_cycles, last_cycle, last_id = [], None, 0
    for cycle, turn, name, position in turns:
        cid = [k for k, v in NAMES.items() if v == name][0]
        if cycle != last_cycle:
            if last_cycle is not None and cycle != last_cycle + 1:
                cyc_ok, cyc_detail = False, f"cycle jumped {last_cycle}->{cycle}"
                break
            seen_cycles.append(cycle)
            last_cycle, last_id = cycle, 0
        if cid <= last_id:
            cyc_ok, cyc_detail = False, f"turn {turn}: car {cid} after car {last_id} in cycle {cycle}"
            break
        last_id = cid
    check("cyclic turn order (car ids ascend 1..6 inside each cycle)", cyc_ok, cyc_detail)
    check("cycles are numbered 1..N with no gaps", seen_cycles == list(range(1, len(seen_cycles) + 1)),
          f"{len(seen_cycles)} cycles")

    # 3. movement per turn == speed * quantum / 1000
    prev = {i: 0.0 for i in SPEEDS}
    mv_ok, mv_detail = True, ""
    for cycle, turn, name, position in turns:
        cid = [k for k, v in NAMES.items() if v == name][0]
        expect = min(FINISH, prev[cid] + SPEEDS[cid] * quantum / 1000.0)
        # the program prints positions with %.1f, so allow half a unit of
        # the last printed digit when comparing against the exact value
        if abs(expect - position) > 0.0500001:
            mv_ok, mv_detail = False, f"turn {turn} {name}: got {position} expected {expect:.1f}"
            break
        prev[cid] = position
    check("position delta per turn == speed * quantum / 1000", mv_ok, mv_detail)

    # 4. finished cars never take another turn
    finished_at, skip_ok, skip_detail = {}, True, ""
    for cycle, turn, name, position in turns:
        cid = [k for k, v in NAMES.items() if v == name][0]
        if cid in finished_at:
            skip_ok, skip_detail = False, f"turn {turn}: {name} ran again after finishing at turn {finished_at[cid]}"
            break
        if position >= FINISH:
            finished_at[cid] = turn
    check("a car that reached the finish line gets no further turn", skip_ok, skip_detail)

    # 5. finishing order in the results block matches the order cars crossed
    crossed = sorted(finished_at.items(), key=lambda kv: kv[1])
    actual = [f[1] for f in fin]
    check("finishing order matches the order the cars crossed the line",
          [c[0] for c in crossed] == actual,
          f"crossed={[c[0] for c in crossed]} printed={actual}")
    check("all 6 cars finished", len(actual) == 6 and len(set(actual)) == 6, str(actual))
    check("every finishing row says position 100.0 and Finished",
          all(abs(f[3] - FINISH) < 1e-9 and f[4] == "Finished" for f in fin))
    check("winner is the first car in the finishing order",
          winner is not None and winner[1] == actual[0] and winner[0] == NAMES[actual[0]],
          str(winner))

    # 6. program reached its end
    tail = open(path).read()
    check("program printed the successful-termination line",
          "Race program terminated successfully." in tail)

    # 7. compare against the independent model
    m_order, m_turns, m_per_car = model(quantum)
    check("independent model predicts the same finishing order",
          m_order == actual, f"model={m_order} program={actual}")
    check("independent model predicts the same number of turns",
          m_turns == len(turns), f"model={m_turns} program={len(turns)}")

    print(f"\nturns={len(turns)} cycles={len(seen_cycles)} finishing_order={actual} winner={winner}")
    print(f"turns per car: " + ", ".join(f"{NAMES[i]}={n}" for i, n in sorted(m_per_car.items())))
    print("RESULT: " + ("ALL CHECKS PASSED" if fails == 0 else f"{fails} CHECK(S) FAILED"))
    return 1 if fails else 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
