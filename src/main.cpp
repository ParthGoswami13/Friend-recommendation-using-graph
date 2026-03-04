#include <bits/stdc++.h>
using namespace std;

unordered_map<int, unordered_set<int>> adj;

void loadUsers() {
    ifstream fin("data/users.txt");
    int u;
    while (fin >> u) adj[u];
    fin.close();
}

void loadFriends() {
    ifstream fin("data/friends.txt");
    int u, v;
    while (fin >> u >> v) {
        adj[u].insert(v);
        adj[v].insert(u);
    }
    fin.close();
}

void addUser(int u) {
    if (adj.count(u)) {
        cout << "User already exists\n";
        return;
    }
    ofstream fout("data/users.txt", ios::app);
    fout << u << "\n";
    fout.close();
    adj[u];
}

void addFriendship(int u, int v) {
    if (u == v || !adj.count(u) || !adj.count(v) || adj[u].count(v)) {
        cout << "Invalid or duplicate friendship\n";
        return;
    }
    ofstream fout("data/friends.txt", ios::app);
    fout << u << " " << v << "\n";
    fout.close();
    adj[u].insert(v);
    adj[v].insert(u);
}

void showFriends(int u) {
    if (!adj.count(u)) {
        cout << "User not found\n";
        return;
    }
    cout << "Friends of " << u << ": ";
    for (int v : adj[u]) cout << v << " ";
    cout << "\n";
}

void recommendFriends(int u, int K = 3) {
    if (!adj.count(u)) {
        cout << "User not found\n";
        return;
    }

    unordered_map<int, int> mutual;
    unordered_map<int, int> depthBonus;

    queue<pair<int,int>> q;
    unordered_set<int> visited;

    visited.insert(u);
    q.push({u, 0});

    while (!q.empty()) {
        auto [curr, depth] = q.front();
        q.pop();

        if (depth == 2) continue;

        for (int v : adj[curr]) {
            if (!visited.count(v)) {
                visited.insert(v);
                q.push({v, depth + 1});

                if (depth == 1 && !adj[u].count(v)) {
                    mutual[v]++;
                    depthBonus[v] = 2;
                }
            }
        }
    }

    priority_queue<pair<int,int>> pq;

    for (auto &p : mutual) {
        int score = (2 * p.second) + depthBonus[p.first];
        pq.push({score, p.first});
    }

    if (pq.empty()) {
        cout << "No recommendations\n";
        return;
    }

    cout << "Top Friend Recommendations:\n";
    while (!pq.empty() && K--) {
        auto [score, user] = pq.top();
        pq.pop();
        cout << "User " << user << " (Score: " << score << ")\n";
    }
}

void dfs(int u, unordered_set<int> &vis) {
    vis.insert(u);
    for (int v : adj[u])
        if (!vis.count(v))
            dfs(v, vis);
}

void countCommunities() {
    unordered_set<int> vis;
    int components = 0;

    for (auto &p : adj) {
        if (!vis.count(p.first)) {
            dfs(p.first, vis);
            components++;
        }
    }

    cout << "Total Friend Communities: " << components << "\n";
}

int main() {
    loadUsers();
    loadFriends();

    int choice;
    while (true) {
        cout << "\n1 Add User\n2 Add Friendship\n3 Show Friends\n4 Recommend Friends\n5 Count Communities\n6 Exit\n";
        cin >> choice;

        if (choice == 1) {
            int u; cin >> u;
            addUser(u);
        }
        else if (choice == 2) {
            int u,v; cin >> u >> v;
            addFriendship(u,v);
        }
        else if (choice == 3) {
            int u; cin >> u;
            showFriends(u);
        }
        else if (choice == 4) {
            int u; cin >> u;
            recommendFriends(u);
        }
        else if (choice == 5) {
            countCommunities();
        }
        else break;
    }
    return 0;
}
