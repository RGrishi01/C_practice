#include <bits/stdc++.h>
using namespace std;

void bfs(vector<vector<int>>& adjList, vector<bool> visitedNode,
         int startNode) {
  queue<int> q;
  q.push(startNode);
  cout << "bfs: ";

  while (!q.empty()) {
    int currentNode = q.front();
    visitedNode[currentNode] = true;
    q.pop();
    cout << currentNode;
    for (int& node : adjList[currentNode]) {
      if (!visitedNode[node]) {
        visitedNode[node] = true;
        q.push(node);
      }
    }
  } 
}

void dfs(vector<vector<int>>& adjList, vector<bool>& visitedNode,
         int startNode) {
  stack<int> st;
  st.push(startNode);
  cout << "dfs: ";

  while (!st.empty()) {
    int currentNode = st.top();
    visitedNode[currentNode] = true;
    st.pop();
    cout << currentNode;
    for (int& node : adjList[currentNode]) {
      if (!visitedNode[node]) {
        visitedNode[node] = true;
        st.push(node);
      }
    }
  }
}

void addEdge(vector<vector<int>>& adjList, int u, int v) {
  adjList[u].push_back(v);
}

int main() {
  int vertices = 5;
  vector<vector<int>> adjList(vertices);
  addEdge(adjList, 0, 1);
  addEdge(adjList, 0, 2);
  addEdge(adjList, 1, 3);
  addEdge(adjList, 1, 4);
  addEdge(adjList, 2, 4);

  vector<bool> visitedNode(vertices, false);
  bfs(adjList, visitedNode, 0);
  cout << "\n";
  dfs(adjList, visitedNode, 0);
  return 0;
}