# HAI716I – Project 2 (part 2), Subject B: the t-shirt game

Master Imagine, Université de Montpellier – Guimaraes Caixeta Silva Amanda, 2026

Simulation of a population of agents that must agree on a convention (red or blue t-shirt) with no leader and no global view (Shoham and Tennenholtz, course 5). Different update rules are compared, then the game itself is modified.

The lab notebook (protocol, predictions, results, dead ends) is in the `journal` of this repository.

## Layout

```
Project-2/
├── Makefile
├── src/
│   ├── main.cpp            command line, experiment loop
│   ├── core/
│   │   ├── game.h/.cpp     population, pairing, rounds, consensus test
│   │   └── decision.h/.cpp update rules
│   └── shared/
│       ├── agent.h         agent state (shirt, points, stubborn flag)
│       ├── round.h
│       └── strategyName.h  enums (strategies, modifications)
├── bin/                    executable (generated)
└── obj/                    object files (generated)
```

## Build

From the `Project-2` directory:

```
make
```

Requires a C++ compiler with `<random>` (C++11 or later, tested with g++). The executable is `bin/tshirt` in the commands below.

## The game

1. `N` agents, each with a red and a blue t-shirt, wear one at random at round 0 (probability 1/2).
2. Each round, agents are paired at random (the population is shuffled and paired two by two). Each agent only sees its partner's colour and wins if it matches its own.
3. After the round, each agent keeps its colour or changes it according to its update rule.

A game stops when everybody has the same colour (consensus) or when the maximum number of rounds is reached. With the `stubborn` modification, consensus means that all agents able to change colour share the same colour (stubborn agents are excluded from the test).

## Update rules

| Name (command line) | Rule | Origin |
|---|---|---|
| `simple` | Simple majority: take the colour seen most often among partners. Ties keep the current colour. | course |
| `accumulated` | Highest accumulated reward: +1 for a win and −1 for a loss, credited to the colour worn; take the colour with the larger total. Ties keep the current colour. | course |
| `voter` | Voter model: after each game, copy the partner's colour with probability 0.5. | new rule |
| `threshold` | Majority with threshold θ: change colour only if the other colour makes up more than θ of the partners seen. | new rule |

## Modifications (step 3)

| Name (`--mod`) | Effect |
|---|---|
| `none` | Base game |
| `stubborn` | Each agent is stubborn with probability 0.05 (drawn at creation) and never changes colour |
| `memory` | Agents forget their history (points reset to 0) every `--period` rounds |

## Fixed protocol

These values are constants in `src/main.cpp` and cannot be changed from the command line:

| Parameter | Value |
|---|---|
| Agents (`N`) | 100 |
| Maximum rounds per game | 1000 |
| Games | 100 |
| Initial probability of red | 0.5 |

## Usage

```
bin/tshirt <strategy> [--mod <none|stubborn|memory>] [--theta <x>] [--period <k>]
```

- `<strategy>`: `simple`, `accumulated`, `voter` or `threshold`
- `--mod`: modification, default `none`
- `--theta <x>`: threshold in [0.5, 1), default 0.6. Only valid with the `threshold` strategy.
- `--period <k>`: memory reset every `k` rounds, default 10. Only valid with `--mod memory`.

Invalid combinations (for example `--theta` with another strategy) are rejected with an error message and the usage text.

## Commands to rerun every simulation

**Step 1 – base game, rules from the course**

```
bin/tp2 accumulated
bin/tp2 simple
```

**Step 2 – new rules**

```
bin/tp2 voter
bin/tp2 threshold --theta 0.5
bin/tp2 threshold --theta 0.6
bin/tp2 threshold --theta 0.7
```

**Step 3 – modified game**

```
bin/tp2 accumulated --mod stubborn
bin/tp2 accumulated --mod memory --period 5
bin/tp2 accumulated --mod memory --period 10
```

Any strategy can be combined with any modification, for example `bin/tshirt simple --mod stubborn`.

To keep the output of a run:

```
bin/tshirt accumulated > out.txt
```

## Output

Each run prints three blocks.

**1. Protocol header.** Strategy, modification, `N`, maximum rounds, number of games, and `theta` or the reset period when they apply. It documents the experiment and is copied into the journal.


| Field | Meaning |
|---|---|
| `rounds` | number of rounds played (the limit, 1000, if the game did not converge) |
| `winner` | colour held by the most agents at the end (`RED`, `BLUE`, or `-` for a tie) |
| `start` | blue/red agents at round 0 |
| `final` | blue/red agents at the end |
| `stubborn` | blue/red stubborn agents (only with `--mod stubborn`) |
| `consensus` | `yes` if the end condition was reached before the round limit |

**3. Final result**: number of games with consensus and without.

Example (`bin/tshirt accumulated --mod memory --period 10`):

```
=== HAI716I Projet 2 (partie 2), Sujet B : jeu du tee-shirt ===
strategy     : ACCUMULATED_RESPONSE
modification : MEMORY_LOSS
agents       : 100
max rounds   : 1000
games        : 100
reset period : 10 rounds
================================================================

rounds=21 winner=RED start=46/54 final=0/100 consensus=yes
rounds=15 winner=RED start=43/57 final=0/100 consensus=yes
rounds=19 winner=RED start=42/58 final=0/100 consensus=yes
...

Final result:
  consensus    : 100
  no consensus : 0
```

With `--mod stubborn`, each line also carries the stubborn counts, for example `rounds=27 winner=RED start=46/54 final=3/97 stubborn=3/4 consensus=yes`. The consensus test then ignores stubborn agents, so `final` still shows the stubborn dissenters.

The header prints the strategy and modification by their internal names (`ACCUMULATED_RESPONSE`, `MEMORY_LOSS`, ...), while the command line uses the short names (`accumulated`, `memory`, ...).

To keep a run and compute statistics (mean and median of `rounds`, share of games won by the initial majority), redirect the output to a file:

```
bin/tp2 accumulated > out.txt
```