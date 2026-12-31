# CampusNav — C++ Graph Route Planner

A command-line application that models a fictional university campus as a weighted graph. It demonstrates practical use of graph algorithms, data structures, object-oriented design and C++17. Created with AI assistance as an educational project.

## Features

- Find the shortest walking distance using Dijkstra's algorithm.
- Find a route with the fewest walkways using breadth-first search (BFS).
- Compare the two objectives and understand why they can give different routes.
- List locations and distances, temporarily close walkways, and recalculate routes.
- Handle disconnected graphs, invalid input, and identical start/end locations.

## Example campus

The built-in fictional map includes a library, academic block, computer lab, cafeteria, hostel, auditorium, sports centre and main gate. Each undirected edge has a positive weight in metres. This is a simulation, not a real campus map.

## Build and run

Requires a C++17 compiler (e.g. g++).

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp graph.cpp -o campusnav
./campusnav
```

On Windows, use `campusnav.exe` instead. If Make is installed, run `make` and `make test`.

## Automated tests

```bash
g++ -std=c++17 tests.cpp graph.cpp -o tests
./tests
```

Tests exercise shortest distance, minimum-hop routing, closed paths, disconnected locations, duplicate connections and invalid distances.

## Design

- `graph.hpp` / `graph.cpp`: graph model and algorithms, independent of the CLI.
- `main.cpp`: menu, input validation and route display.
- `tests.cpp`: deterministic algorithm tests.

## Core concepts

Dijkstra uses a min-priority queue and distance relaxation. BFS uses a FIFO queue and guarantees minimum hop count in an unweighted graph. Both maintain parent maps so the route can be reconstructed.

For the normal adjacency-list algorithm, Dijkstra takes O((V + E) log V) with a binary heap, and BFS takes O(V + E). This implementation additionally uses ordered map/set lookups for named locations and closed-edge filtering, which add logarithmic overhead. Both store O(V + E) graph data.

## Suggested extensions

- Read a custom graph from a CSV file.
- Add a route cost based on accessibility or estimated walking time.
- Introduce A* after adding coordinates.
- Add more test cases that compare equal-weight alternative routes.

Review and modify the code yourself before presenting it in interviews.
