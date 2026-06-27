# Mars Space Exploration Simulation

A C++ simulation of a Mars mission control center for the Data Structures and Algorithms course. The base station loads mission and rover data from an input file, assigns rovers to missions over a series of simulated days, tracks each mission through its lifecycle, and produces an output file with mission statistics.

## Overview

The station manages three rover types (Normal, Polar, Digging) and three mission types (Normal, Polar, Digging). Each day, the station processes requests, moves rovers in and out of checkup, advances missions through their states, and assigns ready missions to available rovers. The simulation ends when all missions reach the DONE list (except aborted missions).

A day on Mars is 25 hours, which is used when converting target distance and rover speed into travel days.

### Mission States

```
RDY  ->  OUT  ->  EXEC  ->  BACK  ->  DONE
```

- **RDY** – ready to be assigned to a rover
- **OUT** – launched and traveling to the target location
- **EXEC** – reached the target and executing
- **BACK** – finished execution and returning to the station
- **DONE** – returned to the base station

### Key Definitions

- `WDays = LDay - RDay`
- `TDays = WDays + 2 * TravelDays + Duration`
- `FDay = RDay + WDays + TDays`

## Project Structure

### Data Structures
| File | Purpose |
|------|---------|
| `Node.h`, `QueueADT.h`, `LinkedQueue.h` | Linked queue implementation |
| `StackADT.h`, `ArrayStack.h` | Array-based stack |
| `priNode.h`, `priQueue.h`, `PriQueue.h` | Priority queue |
| `DerivedDS.h` | `RDY_NM` and `OUT_missions` (derived queues with `findAndRemove` for abort support) |

### Domain Classes
| File | Purpose |
|------|---------|
| `Mission.h` / `Mission.cpp` | `Mission` base class and `NormalMission`, `PolarMission`, `DiggingMission` |
| `Rover.h` / `Rover.cpp` | `Rover` base class and `NormalRover`, `PolarRover`, `DiggingRover` |
| `Request.h` / `Request.cpp` | Abstract `request` base class and `newRequest`, `abortRequest` |
| `MarsStation.h` / `MarsStation.cpp` | Main controller managing all lists and the simulation loop |

### Entry Points
| File | Purpose |
|------|---------|
| `main.cpp` | Runs the full simulation |
| `DS_Test.cpp` | Standalone tests for the data structures (Phase 1.2) |

### Build Scripts
| File | Purpose |
|------|---------|
| `compile.sh` | Builds the simulation into `simulation` |
| `compile_test.sh` | Builds the data structure tests into `ds_test` |

## Building and Running

### Simulation
```bash
./compile.sh
./simulation
```
The program prompts for an input filename, a mode (`I` interactive / `S` silent), and an output filename.

- **Interactive mode** prints the status of every list each day and pauses for Enter.
- **Silent mode** runs to completion and only writes the output file.

### Data Structure Tests
```bash
./compile_test.sh
./ds_test
```

## Input File Format

```
D  P  N            (number of Digging, Polar, Normal rovers)
SD SP SN           (rover speeds in km/h)
M  CD CP CN        (missions before checkup, checkup durations for D/P/N)
K                  (number of requests)
```
Followed by `K` request lines:

- New mission: `R TYP RDAY DUR TLOC ID`
  (`TYP` is `D`, `P`, or `N`)
- Abort mission: `X XD ID`

Requests are already sorted by request day in ascending order.

## Output File Format

One line per DONE mission, sorted by `FDay` in descending order:

```
FDay  ID  RDay  WDays  MDUR  TDays
```

Followed by summary statistics:
- Total simulation days
- Total missions / rovers and counts per type
- Average WDays, MDUR, and TDays
- `Avg_Wait / Avg_Exec %`
- Auto-aborted polar missions %

## Mission Assignment Rules

- **Polar missions:** assign to a Polar rover; if none, a Normal rover; if none, a Digging rover.
- **Digging missions:** assign to a Digging rover only.
- **Normal missions:** assign to a Normal rover; if none, a Polar rover.
- If no appropriate rover is available, the mission waits until the next day.
- A Polar mission waiting in the ready list longer than double its duration is automatically aborted.


