// https://leetcode.com/problems/all-ancestors-of-a-node-in-a-directed-acyclic-graph/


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

    void dfsTraversal(vvi& adj, int anc, int u, vvi& result) {

        // visiting all the adjacent node of u
        for (int& v : adj[u]) {
            // put u as ancestor of v node
            // u = ancestor
            // v = current node (neighbour node)

            // some checks like - empty or node already exist
            if (result[v].empty() || result[v].back() != anc) {
                result[v].push_back(anc);
                dfsTraversal(adj, anc, v, result);
            }
        }

        return;
    }

    vector<vector<int>> getAncestors(int n, vector<vector<int>>& edges) {
        // main idea
        // dfs traversal and then get set the acestor of each node which we are
        // visiting from that node we started ex - start from 0, we set 0 as
        // acentor of all which we can visit that's the overall idea behind this

        vvi adj(n);

        // building the adj list
        for (vi& pair : edges) {
            int u = pair[0];
            int v = pair[1];
            // u -------> v
            adj[u].push_back(v);
        }

        vvi result(n);

        for (int anc = 0; anc < n; anc++) {
            // no need of visited here
            // as we visit from each anc node to every node

            // sending the anc as anc and the fist node
            // but in bfs recursion calling anc remain same for each call
            // and u is used for traversal as dfs
            dfsTraversal(adj, anc, anc, result);
        }

        return result;
    }
};