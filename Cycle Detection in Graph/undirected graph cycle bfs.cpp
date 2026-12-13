// https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1


class Solution {
  public:
    using vi = vector<int>;
    using vvi = vector<vi>;
    

    bool solve(vvi &adj, int u, vi &visited, vi &parent) {
        // using dfs traversal
        queue<int> que;
        
        que.push(u);
        visited[u] = true;
        // set the parent of start node as -1
        parent[u] = -1;
        
        
        while(!que.empty()) {
            int u = que.front();
            que.pop();
            
            for(int &v: adj[u]) {
                // check for cycle
            
                // bfs traversal
                if(!visited[v]) {
                    que.push(v);
                    visited[v] = true;
                    parent[v] = u;
                } else if(parent[u] != v) return true;
            }
            
        }
        
        return false;
    }
    
    bool isCycle(vector<vector<int>>& adj) {
        // Code here
        // we have to track the parent along with
        // thr visited node to check for cycle
        
        // case for cycle -
        // node visted and that node is not parent of current node
        int n = adj.size();
        
        vi visited(n, false);
        
        vi parent(n, -1);
        
        //bool res = solve(adj, 0, visited, parent);
        
        // return res;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                if (solve(adj, i, visited, parent))
                    return true;
            }
        }
        return false;
        
    }
};