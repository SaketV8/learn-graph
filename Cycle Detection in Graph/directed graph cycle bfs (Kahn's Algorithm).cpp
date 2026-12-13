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

    void bfsCycleCheck(vvi &adj, vi &inDegree, vi &result) {
      queue<int> que;

      // push all the value with indegree = 0 in the queu
      for (int i = 0; i < inDegree.size(); i++) {
        if (inDegree[i] == 0) {
          que.push(i);
        }
      }

      while (!que.empty()) {
        int u = que.front();
        que.pop();

        result.push_back(u);

        for (int &v : adj[u]) {
          inDegree[v]--;

          if (inDegree[v] == 0) {
            que.push(v);
          }
        }
      }
    }

    bool isCyclic(vector<vector<int>> &adj) {
      // using the bfs in cycle detection for directed graph

      // MAIN IDEA:
      // we know only DAG have topological sort
      // it means it any graph does not have topological sort it means
      // it is cyclic
      // so we will use the kahn's algo and try to finf the topo sort
      // if topo sort not possible then it is cyclic

      int n = adj.size();

      // populating the inDegree

      vi inDegree(n);

      for (int u = 0; u < n; u++) {
        for (int &v : adj[u]) {
          inDegree[v]++;
        }
      }

      vi result;

      // call this once ('kahn's algo work this way)
      bfsCycleCheck(adj, inDegree, result);
      
      // is the toto sort result size is n, it means graph is DAG
      // it means it is not cyclic so we return false, otherwise true
      return result.size() == n ? false : true;
    }
};