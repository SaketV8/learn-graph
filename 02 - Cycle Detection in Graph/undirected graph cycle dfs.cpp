// https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1


class Solution {
  public:
    using ll = long long;
    using vi = vector<int>;
    using vl = vector<ll>;
    using vvi = vector<vi>;
    using vvl = vector<vl>;
    using pii = pair<int, int>;
    using pll = pair<ll, ll>;

    const int mod = 1e9 + 7;
    const int INF = 1e9;
    // Algorithm:
    
    // 1. Start DFS from an unvisited node.
    // 2. Mark the current node as visited.
    // 3. Visit all its neighbours one by one.
    // 4. If a neighbour is not visited:
    //  - Make the current node its parent.
    //  - Recursively call DFS on that neighbour.
    // 5. If a neighbour is already visited:
    //  - Check whether that neighbour is the current node's parent.
    //  - If it is the parent, ignore it.
    //  - Otherwise, a cycle exists.
    // 6. Repeat DFS from every unvisited node because the graph might be disconnected.
    
    // faith bfs(...) ==> for given v it visit the node from u and mark it visted
    // and check for cycle in the exploration
    //
    //
    // expectation ==> now bfs(u) 
    // mark visted[u] = true, iterate all neighbour of u
    // if unvisted explore it
    // if visited then check if it is parent
    // and detect cycle
    bool bfs(vvi &adj, int u, vi &visited, vi &parent) {

      visited[u] = true;

      for (int &v : adj[u]) {
        if (!visited[v]) {

          // parent[child] = parent
          parent[v] = u;
          
          if(bfs(adj, v, visited, parent)) return true;
        
        // checking if the child of current node is parent of 
        // current node or not
        } else if (parent[u] != v) {
          return true;
        }
      }

      return false;
    }

    bool isCycle(vector<vector<int>> &adj) {
      // Code here
      // using the dfs

      int n = adj.size();

      vi visited(n, false);
      vi parent(n, -1);

      for (int i = 0; i < n; i++) {
        if (!visited[i]) {
          if (bfs(adj, i, visited, parent))
            return true;
        }
      }

      return false;
    }
};

// case for cycle
// visited & parent ==> okay
// visited but not parent ==> not okay ==> cycle