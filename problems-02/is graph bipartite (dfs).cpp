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

    bool checkBipertate(vvi& adj, int u, vi& color, int currColor) {
        color[u] = currColor;

        // trick to get the next color
        // currColor - 1 = nextColor
        // ex- 
        // 1 - 1 = 0;
        // 1 - 0 = 1;

        int nextColor = 1 - currColor;

        // get all adjacent node of u
        for(int &v: adj[u]) {
            // check for adjcent color not same
            if(color[v] == currColor) {
                return false;
            }

            // if not visited
            if(color[v] == -1) {
                if(!checkBipertate(adj, v, color, nextColor)) {
                    return false;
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

        for(int i = 0; i < n; i++) {
            // if not visited
            if(color[i] == -1) {
                // 1 = red color to get start
                if(!checkBipertate(graph, i, color, 1)) {
                    return false;
                }
            }
        }

        return true;
    }
};