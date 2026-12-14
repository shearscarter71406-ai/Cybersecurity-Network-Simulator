
# Cybersecurity Network Defense Simulator

## Project Description
A C++ console application that simulates a small computer network and demonstrates how data structures and algorithms can be applied to cybersecurity.

## Features
- Add, search, remove, and display network devices.
- Manage network connections and display network topology.
- Analyze network connectivity using BFS and DFS.
- Calculate the lowest-risk path between devices using Dijkstra's algorithm.
- Generate and manage security alerts.
- Organize incoming alerts using a FIFO queue.
- Prioritize security alerts based on severity.
- Process the highest-severity alerts first.
- Maintain and sort security alert history.

## Data Structures and Algorithms
- Linked Lists: Maintains a history of security alerts.
- Queues: Processes incoming alerts in first-in, first-out order.
- Priority Queues
- Hash Tables: Stores network devices and allows efficient IP address lookup.
- Graphs: Represents network devices and their connections.
- Breadth-First Search (BFS): Explores connected network devices.
- Depth-First Search (DFS): Traverses network connections.
- Dijkstra's Algorithm: Finds the path with the lowest total connection risk.
- Sorting Algorithms: Organizes security alerts by severity.

## Technologies
- C++
- Visual Studio Code
- Git and GitHub

## Compilation
Compile with:
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Device.cpp src/Network.cpp src/Alert.cpp src/SecurityManager.cpp -o simulator

Run with:
.\simulator.exe

## Testing
- Device creation, searching, removal, and duplicate prevention.
- Network connections and invalid connection handling.
- BFS and DFS network traversal.
- Dijkstra's lowest-risk path calculation.
- Security alert creation and severity validation.
- FIFO incoming alert processing.
- Priority queue alert processing.
- Alert history management and sorting.
- Empty queue handling.

## Author
Carter Shears
