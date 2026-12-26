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

    void bfsCycleDetection(vvi& adj, vi &inDegree, vi &safeNode) {
        queue<int> que;

        for(int i = 0; i < inDegree.size(); i++) {
            if(inDegree[i] == 0) {
                que.push(i);
            }
        }

        while(!que.empty()) {
            int u = que.front();
            que.pop();

            safeNode[u] = true;

            // getting all the adjacent node
            for(int &v: adj[u]) {
                inDegree[v]--;

                if(inDegree[v] == 0) {
                    que.push(v);
                }
            }
        }
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        // main idea
        // those node which are part of the cycle are not safe node

        // also every terminal node is safe node (by definition)

        // here we go :)

        // in bfs based cycle detection algorithm (kahn's algorithm)
        // it does not traverse the whole graph so we can not get the safe nodes
        // but if we reverse the graph edge it will traversal all the
        // nodes which are not safe
        // those which are safe node will come in que
        // so while poping we can mark them as safe node

        int n = graph.size();

        // reversing the graph edge
        vvi adj(n);
        for(int u = 0; u < n; u++) {
            for(int &v: graph[u]) {
                adj[v].push_back(u);
            }
        }

        vi inDegree(n);

        for(int u = 0; u < n; u++) {
            for(int &v: adj[u]) {
                inDegree[v]++;
            }
        }

        vi safeNode(n, false);

        bfsCycleDetection(adj, inDegree, safeNode);

        vi result;

        for(int i = 0; i < n; i++) {
            if(safeNode[i]){
                result.push_back(i);
            }
        }

        return result;
    }
};