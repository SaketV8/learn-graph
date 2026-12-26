// https://leetcode.com/problems/find-eventual-safe-states/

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

    bool dfsCycleDetection(vvi& adj, int u, vi& visited, vi& inRecursion) {
        visited[u] = true;

        inRecursion[u] = true;

        for (int& v : adj[u]) {
            if (!visited[v]) {
                if (dfsCycleDetection(adj, v, visited, inRecursion))
                    return true;
            } else if (inRecursion[v]) {
                return true;
            }
        }
        // back track
        inRecursion[u] = false;

        return false;
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        // main idea
        // those node which are part of the cycle are not safe node

        // also every terminal node is safe node (by definition)

        // here we go :)

        // in dfs based cycle detection
        // inrecursion array will have the node which are in cycle
        // marked as true
        // you can check by dry run

        int n = graph.size();

        vi visited(n, false);
        vi inRecursion(n, false);

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfsCycleDetection(graph, i, visited, inRecursion);
            }
        }

        vi result;
        for (int i = 0; i < n; i++) {
            if (!inRecursion[i]) {
                result.push_back(i);
            }
        }

        // debug
        // for (auto u : inRecursion) {
        //     cout << (u ? "true | " : "false | ");
        // }

        return result;
    }
};