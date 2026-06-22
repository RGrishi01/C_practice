// Shortest Path in Directed Acyclic Graph - Topological Sort

#include <bits/stdc++.h>

using namespace std;

class Solution {
 private:
  void topoSort(int node, vector<pair<int, int>> adj[], int vis[],
                stack<int>& st) {
    // This is the function to implement Topological sort.
    vis[node] = 1;
    for (auto it : adj[node]) {
      int v = it.first;
      if (!vis[v]) {
        topoSort(v, adj, vis, st);
      }
    }
    st.push(node);
  }

 public:
  vector<int> shortestPath(int N, int M, vector<vector<int>>& edges) {
    // We create a graph first in the form of an adjacency list.
    vector<pair<int, int>> adj[N];
    for (int i = 0; i < M; i++) {
      int u = edges[i][0];
      int v = edges[i][1];
      int wt = edges[i][2];
      adj[u].push_back({v, wt});
    }
    // A visited array is created with initially
    // all the nodes marked as unvisited (0).
    int vis[N] = {0};
    // Now, we perform topo sort using DFS technique
    // and store the result in the stack st.
    stack<int> st;
    for (int i = 0; i < N; i++) {
      if (!vis[i]) {
        topoSort(i, adj, vis, st);
      }
    }
    // Further, we declare a vector ‘dist’ in which we update the value of the
    // nodes’ distance from the source vertex after relaxation of a particular
    // node.

    vector<int> dist(N);
    for (int i = 0; i < N; i++) {
      dist[i] = 1e9;
    }

    dist[0] = 0;
    while (!st.empty()) {
      int node = st.top();
      st.pop();

      for (auto it : adj[node]) {
        int v = it.first;
        int wt = it.second;

        if (dist[node] + wt < dist[v]) {
          dist[v] = wt + dist[node];
        }
      }
    }

    for (int i = 0; i < N; i++) {
      if (dist[i] == 1e9) dist[i] = -1;
    }
    return dist;
  }
};

int main() {
  int N = 6, M = 7;

  vector<vector<int>> edges = {{0, 1, 2}, {0, 4, 1}, {4, 5, 4}, {4, 2, 2},
                               {1, 2, 3}, {2, 3, 6}, {5, 3, 1}};
  Solution obj;
  vector<int> ans = obj.shortestPath(N, M, edges);

  for (int i = 0; i < ans.size(); i++) {
    cout << ans[i] << " ";
  }

  return 0;
}

// Shortest Path in Undirected Graph with Unit Weights
class Solution1 {
 public:
  vector<int> shortestPath(vector<vector<int>>& edges, int N, int M, int src) {
    // Create an adjacency list of size N for storing the undirected graph.
    vector<int> adj[N];
    for (auto it : edges) {
      adj[it[0]].push_back(it[1]);
      adj[it[1]].push_back(it[0]);
    }

    // A dist array of size N initialised with a large number to
    // indicate that initially all the nodes are untraversed.

    int dist[N];
    for (int i = 0; i < N; i++) dist[i] = 1e9;
    // BFS Implementation.
    dist[src] = 0;
    queue<int> q;
    q.push(src);
    while (!q.empty()) {
      int node = q.front();
      q.pop();
      for (auto it : adj[node]) {
        if (dist[node] + 1 < dist[it]) {
          dist[it] = 1 + dist[node];
          q.push(it);
        }
      }
    }
    // Updated shortest distances are stored in the resultant array ‘ans’.
    // Unreachable nodes are marked as -1.
    vector<int> ans(N, -1);
    for (int i = 0; i < N; i++) {
      if (dist[i] != 1e9) {
        ans[i] = dist[i];
      }
    }
    return ans;
  }
};

int main() {
  int N = 9, M = 10;
  vector<vector<int>> edges = {{0, 1}, {0, 3}, {3, 4}, {4, 5}, {5, 6},
                               {1, 2}, {2, 6}, {6, 7}, {7, 8}, {6, 8}};

  Solution1 obj;
  vector<int> ans = obj.shortestPath(edges, N, M, 0);

  for (int i = 0; i < ans.size(); i++) {
    cout << ans[i] << " ";
  }

  return 0;
}

// Print shortest path
class Solution3 {
 public:
  vector<int> shortestPath(int n, int m, vector<vector<int>>& edges) {
    // Create an adjacency list of pairs of the form node1 -> {node2, edge
    // weight} where the edge weight is the weight of the edge from node1 to
    // node2.
    vector<pair<int, int>> adj[n + 1];
    for (auto it : edges) {
      adj[it[0]].push_back({it[1], it[2]});
      adj[it[1]].push_back({it[0], it[2]});
    }
    // Create a priority queue for storing the nodes along with distances
    // in the form of a pair { dist, node }.
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>>
        pq;

    // Create a dist array for storing the updated distances and a parent array
    // for storing the nodes from where the current nodes represented by indices
    // of
    // the parent array came from.
    vector<int> dist(n + 1, 1e9), parent(n + 1);
    for (int i = 1; i <= n; i++) parent[i] = i;

    dist[1] = 0;

    // Push the source node to the queue.
    pq.push({0, 1});
    while (!pq.empty()) {
      // Topmost element of the priority queue is with minimum distance value.
      auto it = pq.top();
      pq.pop();
      int node = it.second;
      int dis = it.first;

      // Iterate through the adjacent nodes of the current popped node.
      for (auto it : adj[node]) {
        int adjNode = it.first;
        int edW = it.second;

        // Check if the previously stored distance value is
        // greater than the current computed value or not,
        // if yes then update the distance value.
        if (dis + edW < dist[adjNode]) {
          dist[adjNode] = dis + edW;
          pq.push({dis + edW, adjNode});

          // Update the parent of the adjNode to the recent
          // node where it came from.
          parent[adjNode] = node;
        }
      }
    }

    // If distance to a node could not be found, return an array containing -1.
    if (dist[n] == 1e9) return {-1};

    // Store the final path in the ‘path’ array.
    vector<int> path;
    int node = n;

    // Iterate backwards from destination to source through the parent array.
    while (parent[node] != node) {
      path.push_back(node);
      node = parent[node];
    }
    path.push_back(1);

    // Since the path stored is in a reverse order, we reverse the array
    // to get the final answer and then return the array.
    reverse(path.begin(), path.end());
    return path;
  }
};

int main() {
  // Driver Code

  int V = 5, E = 6;
  vector<vector<int>> edges = {{1, 2, 2}, {2, 5, 5}, {2, 3, 4},
                               {1, 4, 1}, {4, 3, 3}, {3, 5, 1}};
  Solution obj;
  vector<int> path = obj.shortestPath(V, E, edges);

  for (int i = 0; i < path.size(); i++) {
    cout << path[i] << " ";
  }
  cout << endl;
  return 0;
}