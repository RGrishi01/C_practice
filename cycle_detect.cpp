#include <bits/stdc++.h>
using namespace std;

// undirected graph
class Solution {
 private:
  bool dfs(int node, int parent, int vis[], vector<int> adj[]) {
    vis[node] = 1;
    // visit adjacent nodes
    for (auto adjacentNode : adj[node]) {
      // unvisited adjacent node
      if (!vis[adjacentNode]) {
        if (dfs(adjacentNode, node, vis, adj) == true) return true;
      }
      // visited node but not a parent node
      else if (adjacentNode != parent)
        return true;
    }
    return false;
  }

 public:
  // Function to detect cycle in an undirected graph.
  bool isCycle(int V, vector<int> adj[]) {
    int vis[V] = {0};
    // for graph with connected components
    for (int i = 0; i < V; i++) {
      if (!vis[i]) {
        if (dfs(i, -1, vis, adj) == true) return true;
      }
    }
    return false;
  }
};

int main() {
  // V = 4, E = 2
  vector<int> adj[4] = {{}, {2}, {1, 3}, {2}};
  Solution obj;
  bool ans = obj.isCycle(4, adj);
  if (ans)
    cout << "1\n";
  else
    cout << "0\n";
  return 0;
}

// directed graph
class Solution1 {
 private:
  bool dfsCheck(int node, vector<int> adj[], int vis[], int pathVis[]) {
    vis[node] = 1;
    pathVis[node] = 1;

    // traverse for adjacent nodes
    for (auto it : adj[node]) {
      // when the node is not visited
      if (!vis[it]) {
        if (dfsCheck(it, adj, vis, pathVis) == true) return true;
      }
      // if the node has been previously visited
      // but it has to be visited on the same path
      else if (pathVis[it]) {
        return true;
      }
    }

    pathVis[node] = 0;
    return false;
  }

 public:
  // Function to detect cycle in a directed graph.
  bool isCyclic(int V, vector<int> adj[]) {
    int vis[V] = {0};
    int pathVis[V] = {0};

    for (int i = 0; i < V; i++) {
      if (!vis[i]) {
        if (dfsCheck(i, adj, vis, pathVis) == true) return true;
      }
    }
    return false;
  }
};

int main() {
  // V = 11, E = 11;
  vector<int> adj[11] = {{}, {2}, {3}, {4, 7}, {5}, {6},
                         {}, {5}, {9}, {10},   {8}};
  int V = 11;
  Solution1 obj;
  bool ans = obj.isCyclic(V, adj);

  if (ans)
    cout << "True\n";
  else
    cout << "False\n";

  return 0;
}
