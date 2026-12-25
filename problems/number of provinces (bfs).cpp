// https://leetcode.com/problems/number-of-provinces/
// https://www.geeksforgeeks.org/problems/number-of-provinces/1

class Solution {
public:
    // without using the adj list
    void bfs(vector<vector<int>>& isConnected, int u, vector<int>& visited) {
        queue<int> que;
        que.push(u);

        visited[u] = true;

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            for (int col = 0; col < isConnected.size(); col++) {
                if (!visited[col] && isConnected[u][col]) {
                    que.push(col);
                    visited[col] = true;
                }
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        // without using the adj list

        int n = isConnected.size();

        vector<int> visited(n, false);

        int count = 0;

        // now bfs with count for each provinces
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                bfs(isConnected, i, visited);
                count++;
            }
        }

        return count;
    }
};