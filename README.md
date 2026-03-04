# Social Media Friend Recommendation System (C++)

## Description
A file-based social media friend recommendation system implemented in C++ using graph data structures.  
Users are modeled as nodes and friendships as edges, enabling efficient friend recommendations.

---

## Functions Overview

### `loadUsers()`
Loads all user IDs from `users.txt` into the graph.

### `loadFriends()`
Loads existing friendships from `friends.txt` and builds the adjacency list.

### `addUser(int userId)`
Adds a new user to the system and stores it in `users.txt`.  
Prevents duplicate user entries.

### `addFriendship(int u, int v)`
Creates a bidirectional friendship between two users.  
Prevents self-loops and duplicate friendships.

### `showFriends(int userId)`
Displays the list of direct friends of a given user.

### `recommendFriends(int userId)`
Recommends new friends using BFS traversal up to depth 2.  
Ranks recommendations using a weighted scoring approach and priority queue.

### `countCommunities()`
Counts the number of disconnected friend communities using DFS traversal.

---

## How to Run

### Compile
```bash
g++ src/main.cpp -o build/social
