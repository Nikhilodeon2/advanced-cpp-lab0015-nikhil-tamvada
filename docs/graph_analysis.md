# Graph Theory Laboratory

## Objective
This lab introduces a simple graph representation and explores core graph operations and algorithms.

## Required operations
Students must implement:

- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- BFS
- DFS
- hasPath
- shortestPath

## Analysis expectations
Students should explain:

- the adjacency list representation and its benefits;
- the time complexity of graph traversal operations;
- the difference between BFS and DFS;
- why shortest path is more complex than connectivity testing;
- how edge weights affect shortest path calculations;
- how graph algorithms scale for large networks.

## Big-O focus
Students should discuss:

- vertex insertion and lookup cost;
- adjacency list traversal cost;
- BFS and DFS complexity;
- path detection and shortest-path complexity;
- space complexity for a sparse graph representation.

## Short writing prompt
Explain why adjacency lists are often preferred over adjacency matrices for sparse graphs, and describe a scenario where a weighted graph is more realistic than an unweighted one.

## Implementation analysis

- Vertices are stored as keys in an adjacency-list map, with outgoing neighbors in each
  list. This uses `O(V + E)` space for a sparse graph.
- Vertex lookup, insertion, and removal use the underlying unordered-map operations,
  with average `O(1)` lookup cost. Removing a vertex also examines incident edges.
- BFS and DFS visit every reachable vertex and edge once, taking `O(V + E)` time and
  `O(V)` auxiliary space. BFS explores nearest vertices first; DFS follows paths deeply
  before backtracking.
- `hasPath` is also `O(V + E)` because it only needs connectivity, not edge costs.
- `shortestPath` uses the Bellman-Ford relaxation approach, so it handles non-negative
  and negative edge weights. It takes `O(VE)` time and `O(V)` space. Dijkstra's
  algorithm would be faster for non-negative weights but cannot directly handle
  negative weights.
- Weighted edges are realistic for navigation, routing, delivery, or network cost
  scenarios, while unweighted graphs model only whether a connection exists.
