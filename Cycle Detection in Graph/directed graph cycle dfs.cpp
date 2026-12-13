// https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1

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
    
    bool cycleDfs(vvi &adj, int u, vi &visited, vi &isRecursionPath) {
        
        visited[u] = true;
        isRecursionPath[u] = true;
        
        for(int &v: adj[u]) {
            if(!visited[v]) {
                if(cycleDfs(adj, v, visited, isRecursionPath)) return true;
            } else if(isRecursionPath[v]) {
                return true;
            }
        }
        
        // back track
        isRecursionPath[u] = false;
        
        return false;
    }
    
    bool isCyclic(vector<vector<int>> &adj) {
      // code here
      int n = adj.size();
      
      vi visited(n, false);
      
      vi isRecursionPath(n, false);
      
      for(int i = 0; i < n; i++) {
          if(!visited[i]) {
              if(cycleDfs(adj, i, visited, isRecursionPath)) return true;
          }
      }
      
      return false;
    }
};