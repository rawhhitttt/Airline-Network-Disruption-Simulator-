# Flight Route Optimizer (C++)

A C++17 project that finds routes between airports and **compares three graph search algorithms** (BFS, Dijkstra and A*) on the same flight network. For each algorithm it reports how long the search took, how many airports it explored, and the distance of the route it found.

Airports are nodes, flights are weighted edges, and the A* search uses **Haversine (great-circle) distance** as its heuristic so it can head straight toward the destination instead of exploring in every direction.

## What it does

- Models a flight network as a graph (adjacency list of airports and flights)
- Finds a route from one airport to another with three algorithms:
  - **BFS** – fewest flights (hops), ignores distance
  - **Dijkstra** – shortest total distance
  - **A\*** – shortest total distance, guided by a Haversine heuristic
- Runs all three on the same graph and prints a side-by-side benchmark
- Generates random airport networks of any size, or loads airports and flights from CSV files

## Sample output

The default run (`app/main.cpp`) builds a random network of 1,000 airports, each linked to its 569 nearest airports, and searches from airport 0 to airport 999:

```
Algorithm   Time(ms)       Visited        Cost
-------------------------------------------------------
BFS         12.7259        979            0
Dijkstra    7.93611        989            13315.6
A*          0.245561       5              13315.6
```

Airports are placed randomly each run, so exact numbers change, but the pattern holds: Dijkstra and A* find routes of the same distance, and A* gets there while exploring far fewer airports.

- **BFS** shows a cost of 0 because it only counts hops and never adds up distances.
- **Visited** is the number of airports taken off the search queue before the destination was reached.

## How the algorithms compare

| Algorithm | Optimizes | Time complexity | Notes |
|---|---|---|---|
| BFS | Number of flights | O(V + E) | Does not use distances, so its route is not the shortest by distance |
| Dijkstra | Total distance | O((V + E) log V) | Explores outward in all directions until it reaches the destination |
| A* | Total distance | O((V + E) log V) worst case | Uses Haversine distance to the destination to prioritize promising airports; typically visits far fewer airports |

Here V is the number of airports and E the number of flights. In the generated networks, flight distances are Haversine distances, so the heuristic never overestimates and A* returns the same shortest distance as Dijkstra.

## Build and run

Requires a C++17 compiler (g++ or clang++).

**Linux / macOS**

```bash
g++ -std=c++17 app/main.cpp src/algorithms/*.cpp src/benchmark/*.cpp src/utils/*.cpp -o FlightRouter
./FlightRouter
```

**Windows**

Run `run.bat`, which compiles the project and starts `FlightRouter.exe`.

### Change the experiment

Edit `app/main.cpp`:

```cpp
Graph g = DataGenerator::generate(1000, 569);  // (airports, connections per airport)
Benchmark::compare(g, 0, 999);                 // (graph, source id, destination id)
```

## Project structure

```
├── app/
│   └── main.cpp                  # builds a graph and runs the benchmark
├── include/
│   ├── Airport.hpp               # id, code, city, latitude, longitude
│   ├── Flight.hpp                # destination, distance, cost
│   ├── Graph.hpp                 # adjacency-list graph of airports and flights
│   ├── PathResult.hpp            # path, cost, nodes visited
│   ├── algorithms/               # BFS, Dijkstra, AStar
│   ├── benchmark/                # Benchmark
│   └── utils/                    # CSVLoader, DataGenerator, Haversine
├── src/                          # implementations of the headers above
├── data/
│   ├── airports.csv              # sample airports (DEL, BOM, BLR, HYD, MAA)
│   └── flights.csv               # sample flights between them
└── run.bat                       # Windows build-and-run script
```

## Data format

`data/airports.csv`

```
id,code,city,lat,lon
0,DEL,Delhi,28.61,77.20
```

`data/flights.csv`

```
src,dest,dist,cost
0,1,1140,4500
```

`CSVLoader::loadAirports` and `CSVLoader::loadFlights` read these files into a `Graph`. The default demo uses the random generator instead, so the CSV loader is not called from `main.cpp` yet.

## Current limitations and ideas

- [ ] Routes are optimized by distance only. Each flight also stores a ticket cost, but it is not used in the search yet.
- [ ] The demo uses generated data. Hooking `CSVLoader` into `main.cpp` would let it run on real airport data.
- [ ] Only one source-destination pair is benchmarked per run. Averaging over many random pairs would give more stable timings.
- [ ] Print the actual route (airport codes along the path), not just the totals.
- [ ] Add unit tests and a CMake build.

## License

Add a license of your choice (MIT is a common default for learning projects).
