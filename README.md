# DSA-Assignment-4-F24-0613
# DSA Assignment 4 - Information and Navigation System

- **Name:** Muhammad Hammad
- **Roll No:** F24-0613
- **Assignment:** ASSIGNMENT 4 (RR = 13, T = 1, U = 3)
- **Repository:** https://github.com/hammad12111/DSA-Assignment-4-F24-0613

## Description
C++ application using hashing, a binary search tree, a weighted graph, Dijkstra with a custom min-heap, and topological sorting.
Parameters: m = 14, h(key) = (ASCII sum + 13) mod 14, BST keys 13 26 39 52 65 78 91 4 17 30, start vertex 6, destination vertex 2.
No STL containers are used.

## Implemented data structures and operations
- Hash table with separate chaining and with linear probing (insert, search, delete, display, load factor, collision count)
- Binary search tree (insert, search, delete with inorder successor, inorder/preorder/postorder, min, max, height)
- Graph with adjacency list (BFS, DFS, alphabetical neighbour order)
- Array-based binary min-heap (insert, extractMin, display) and Dijkstra with lazy insertion
- Kahn's topological sort with array queue and cycle detection

## Compile and run
```
g++ -std=c++11 Source_Code/Assignment4.cpp -o assignment4
./assignment4        # on Windows: assignment4.exe
```
Choose options 1-7 from the menu (7 runs all parts).

## Structure
```
README.md
Source_Code/Assignment4.cpp
Screenshots/
Report/Assignment4_Report.pdf
```
