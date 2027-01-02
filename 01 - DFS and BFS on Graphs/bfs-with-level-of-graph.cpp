// https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1

class Solution {
public:

    using vi = vector<int>;
    using vvi = vector<vi>;
    using vb = vector<bool>;

    // implemented using queue
    void bfsOfGraph(vvi &adj, int u, vb &visited, vvi &result) {

        queue<int> que;

        que.push(u);
        visited[u] = true;

        // now, bfs code
        while(!que.empty()) {

            int size = que.size();

            vi level;

            // traverse all nodes of current level
            for(int i = 0; i < size; i++) {

                int u = que.front();
                que.pop();

                level.push_back(u);

                for(auto &v : adj[u]) {

                    if(!visited[v]) {

                        que.push(v);
                        visited[v] = true;

                    }
                }
            }

            result.push_back(level);
        }
    }

    vector<vector<int>> bfs(vector<vector<int>> &adj) {

        int n = adj.size();

        vvi result;
        vb visited(n, false);

        bfsOfGraph(adj, 0, visited, result);

        return result;
    }
};


/////////////////////////////////////////////////
// count the level
/////////////////////////////////////////////////

class Solution {
public:

    using vi = vector<int>;
    using vvi = vector<vi>;
    using vb = vector<bool>;

    // implemented using queue
    int bfsOfGraph(vvi &adj, int u, vb &visited) {

        queue<int> que;

        que.push(u);
        visited[u] = true;

        int level = 0;

        while(!que.empty()) {

            int size = que.size();

            // process current level
            for(int i = 0; i < size; i++) {

                int u = que.front();
                que.pop();

                for(auto &v : adj[u]) {

                    if(!visited[v]) {

                        que.push(v);
                        visited[v] = true;

                    }
                }
            }

            level++;
        }

        return level;
    }

    int bfs(vector<vector<int>> &adj) {

        int n = adj.size();

        vb visited(n, false);

        return bfsOfGraph(adj, 0, visited);
    }
};