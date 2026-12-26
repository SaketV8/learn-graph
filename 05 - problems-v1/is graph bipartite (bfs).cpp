// https://leetcode.com/problems/is-graph-bipartite/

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

    bool checkBipertateBfs(vvi& adj, int u, vi& color, int currColor) {
        queue<int> que;
        que.push(u);

        color[u] = currColor;

        // trick to get the next color
        // currColor - 1 = nextColor
        // ex-
        // 1 - 1 = 0;
        // 1 - 0 = 1;

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            // get all adjacent node of u
            for (int& v : adj[u]) {
                // check if adjacent color same
                if (color[v] == color[u]) {
                    return false;
                }

                // check if not visited
                else if (color[v] == -1) {
                    // not visited then visit it
                    // visit in bfs by push to que and color
                    // (visited array here is color array)

                    int nextColor = 1 - color[u];
                    que.push(v);
                    color[v] = nextColor;
                }
            }
        }
        return true;
    }
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vi color(n, -1);

        // color ref
        // red = 1
        // green = 0

        for (int i = 0; i < n; i++) {
            // if not visited
            if (color[i] == -1) {
                // 1 = red color to get start
                if (!checkBipertateBfs(graph, i, color, 1)) {
                    return false;
                }
            }
        }

        return true;
    }
};