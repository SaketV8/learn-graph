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
          parent[v] = u;
          
          if(bfs(adj, v, visited, parent)) return true;
          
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