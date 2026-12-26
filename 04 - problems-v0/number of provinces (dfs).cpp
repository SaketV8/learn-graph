// https://leetcode.com/problems/number-of-provinces/
// https://www.geeksforgeeks.org/problems/number-of-provinces/1

class Solution {
public:

    // without using the adj list
    void dfs(vector<vector<int>> &isConnected, int u, vector<int> &visited) {
        if(visited[u]) return;

        visited[u] = true;

        for(int col = 0 ; col < isConnected.size(); col++) {
            // isConnected[i][col] == 1 ---> represents connected node 
            if(!visited[col] && isConnected[u][col] == 1) {
                dfs(isConnected, col, visited);
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        // without using the adj list

        int n = isConnected.size();

        vector<int> visited(n, false);

        int count = 0;

        // now dfs with count for each provinces
        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                dfs(isConnected, i, visited);
                count++;
            }
        }

        return count;
    }
};



/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

class Solution {
public:

    void dfs(vector<vector<int>> &adj, int u, vector<int> &visited) {
        if(visited[u]) return;

        visited[u] = true;

        for(int &v: adj[u]) {
            if(!visited[v]) {
                dfs(adj, v, visited);
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        // adj list out of the given matrix

        int n = isConnected.size();

        vector<vector<int>> adj(n);

        vector<int> visited(n, false);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (isConnected[i][j] == 1) {
                    adj[i].push_back(j);
                }
            }
        }

        int count = 0;

        // now dfs with count for each provinces
        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                dfs(adj, i, visited);
                count++;
            }
        }

        return count;
    }
};