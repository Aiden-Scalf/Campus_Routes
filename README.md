# Campus Routes

Group project for **COT 3400: Design & Analysis of Algorithms** (Fall 2026, FGCU).

This program loads a map of the FGCU campus and answers route and tour queries: the shortest or fastest route between two buildings, and the shortest tour that visits a set of stops and returns to the start.

## Team

- Aiden Scalf
- Abigail Morris
- Cooper Smith
- William Wadsworth

## The data

`fgcu_campus.csv` has 288 lines with no header. Each line is one walkway or road between two locations:

```
"From","To","Heading",Distance (m),Speed (m/s)
```

- 80 locations and 288 directed edges (144 two-way paths, each listed once in each direction).
- Speeds are 1.4 m/s (walking in congested areas), 3.5 m/s (open paths), and 7 m/s (roads).
- Time for one edge = distance / speed.

## How it works

| Requirement | What it does | Status |
|---|---|---|
| R1 | Load the CSV (quote-aware line parser) | Done |
| R2 | Build the vertex list: merge sort, then remove duplicates | Done |
| R3 | Look up a building name to its index (binary search) | Done |
| R4 | Build the adjacency list | Done |
| R5, R6 | Shortest and fastest route with Dijkstra, printed leg by leg | Done |
| R7 | Tour query: brute force and nearest neighbor | Done |

All sorting, searching, and graph algorithms are written by hand, with no library calls for them.

## Build and run

1. Open `Campus_Routes.slnx` in Visual Studio.
2. Set the configuration to **Debug** and **x64**.
3. Build with **Ctrl+Shift+B** and run with **F5**.

`fgcu_campus.csv` has to be in the program's working directory. In Visual Studio that is the folder containing `Campus_Routes.vcxproj` create another folder named data and store the CSV file there.

Expected output right now:

```
Loaded 288 rows, V = 80, E = 288

[r] route  [t] tour [l] list locations  [q] quit:
```

## Files

- `Source1.cpp`: main program
- `fgcu_campus.csv`: campus map data
- `Campus_Routes.vcxproj`, `Campus_Routes.slnx`: Visual Studio project files
