# PPOIS Lab 4 - Generic Programming: Sorting and Containers

## Project Information

- Language: C++17
- Sorting variant: 10
- Graph variant: 10
- Sorting algorithms: Merge Sort and Bozo Sort
- Graph type: Directed graph
- Graph representation: Orthogonal adjacency list

## Task 1 - Generic Sorting

Implement two generic sorting algorithms.

### Merge Sort

- Generic iterator-based implementation.
- Support built-in and user-defined types.
- Support C-style arrays and std::vector.
- Support custom comparison functions.
- Preserve the relative order of equivalent elements.
- Expected time complexity: O(n log n).
- Auxiliary space complexity: O(n).

### Bozo Sort

- Generic iterator-based implementation.
- Support arrays and std::vector.
- Support built-in and user-defined types.
- Support custom comparison functions.
- Randomly swap two elements until sorted.
- Provide an attempt limit to prevent indefinitely running operations.
- Provide deterministic random-generator injection for testing.
- Explain its extremely poor practical performance.

## Task 2 - Generic Directed Graph

Implement a class template Graph<T>.

### Representation

Use an orthogonal adjacency list.

Each vertex maintains:
- Its stored value.
- A reference to its first outgoing edge.
- A reference to its first incoming edge.

Each edge maintains:
- A source vertex reference.
- A destination vertex reference.
- A link to the next outgoing edge.
- A link to the next incoming edge.

Use stable ownership storage for vertices and edges.
The internal representation must remain private.

### Graph Operations

- Check whether a vertex exists.
- Check whether a directed edge exists.
- Get vertex and edge counts.
- Calculate vertex degree.
- Calculate edge degree.
- Calculate incoming and outgoing degrees.
- Add vertices and edges.
- Remove vertices and edges.
- Remove all graph contents.
- Check whether the graph is empty.

### Iterator Requirements

Implement bidirectional iterators for:
- Vertices.
- Edges.
- Edges incident to a vertex.
- Vertices adjacent to a vertex.

Also implement:
- Reverse iterator variants.
- Const iterator variants.
- Iterator-based vertex removal.
- Iterator-based edge removal.

Adjacent vertices will represent outgoing neighbors.
Incoming neighbors will also be accessible through a separate range.

Incident edges will include incoming and outgoing edges, without
counting a self-loop twice.

### Container Requirements

- Default constructor.
- Deep-copy constructor.
- Destructor through RAII.
- Copy-assignment operator.
- Equality and inequality.
- Less-than and greater-than.
- Less-than-or-equal and greater-than-or-equal.
- Public type aliases.
- Text representation using iterators.
- Exceptions for invalid operations.

### Graph Semantics

- Duplicate vertex values are rejected.
- Duplicate directed edges are rejected.
- Self-loops are permitted.
- Vertex degree is incoming degree plus outgoing degree.
- A self-loop contributes two to total vertex degree.
- Edge degree counts other distinct edges sharing either endpoint.
- Graph ordering uses lexicographical comparison of vertices and
  edges in their stored insertion order.

## Project Structure

include/
  sorting/
  graph/
  models/

src/
tests/
  sorting/
  graph/
docs/

## Build and Testing

- C++17
- CMake
- Catch2 3
- CTest
- gcovr
- clang-tidy

The measured domain source must achieve over 90% line coverage.

## Quality Requirements

- Keep the CLI separate from domain logic.
- Use meaningful names.
- Avoid unnecessary abstractions.
- Keep methods approximately 20 lines or shorter.
- Keep lines below 150 characters.
- Use consistent formatting.
- No dead code or unfinished TODOs.

## Git Workflow

Branch: feature/lab4-generic-programming

All changes must be committed incrementally.
Never push directly to main.
Integration happens through an instructor-approved Pull Request.
