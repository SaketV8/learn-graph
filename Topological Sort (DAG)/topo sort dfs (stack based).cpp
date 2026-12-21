// https://www.geeksforgeeks.org/problems/topological-sort/1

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

    void dfsTopoSort(vvi &adj, int u, vi &visited, stack<int> &st) {

      visited[u] = true;

      for (int &v : adj[u]) {
        if (!visited[v]) {
          dfsTopoSort(adj, v, visited, st);
        }
      }

      st.push(u);
      return;
    }

    vector<int> topoSort(vector<vector<int>> &adj) {
      // code here

      // main Idea is that Topological sort is
      // u comes before v
      // u is source || v is the desitnation  or neighbour

      // and this topolpgical is only possible for direct graph
      // and which are not cyclic

      // therefore only for the DAG

      // just do the dfs and put the u and v into stack and then
      // print it out

      int n = adj.size();

      vi visited(n, false);

      stack<int> st;

      for (int i = 0; i < n; i++) {
        if (!visited[i]) {
          dfsTopoSort(adj, i, visited, st);
        }
      }

      // pop from the stack
      vi res;
      while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
      }

      return res;
    }
};