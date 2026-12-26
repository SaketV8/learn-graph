// https://www.geeksforgeeks.org/problems/topological-sort/1

/////////////////////////////////////////////////////////////////////////
///////////////////////// without using visited /////////////////////////
/////////////////////////////////////////////////////////////////////////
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

    void bfsTopoSort(vvi &adj, vi &inDegree, vi &result) {

      queue<int> que;
      // put all value in inDegree with zero in the queue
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

    vector<int> topoSort(vector<vector<int>> &adj) {
      // code here

      int n = adj.size();

      vi result;

      vi inDegree(n);

      // polpulating the inDegree vector
      for (int u = 0; u < n; u++) {
        for (int &v : adj[u]) {
          inDegree[v]++;
        }
      }

      // kahn's algorithm should run only once
      bfsTopoSort(adj, inDegree, result);

      return result;
    }
};



/////////////////////////////////////////////////////////////////////////
//////// using visited [but is it of no use in kahn's algorithm] ////////
/////////////////////////////////////////////////////////////////////////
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

    void bfsTopoSort(vvi &adj, vi &visited, vi &inDegree, vi &result) {

      queue<int> que;
      // put all value in inDegree with zero in the queue
      for (int i = 0; i < inDegree.size(); i++) {
        if (inDegree[i] == 0) {
          visited[i] = true;
          que.push(i);
        }
      }

      while (!que.empty()) {
        int u = que.front();
        que.pop();

        result.push_back(u);

        for (int &v : adj[u]) {
          inDegree[v]--;
          if (!visited[v]) {
            if (inDegree[v] == 0) {
              visited[v] = true;
              que.push(v);
            }
          }
        }
      }
    }

    vector<int> topoSort(vector<vector<int>> &adj) {
      // code here

      int n = adj.size();

      vi visited(n, false);
      vi result;

      vi inDegree(n);

      // polpulating the inDegree vector
      for (int u = 0; u < n; u++) {
        for (int &v : adj[u]) {
          inDegree[v]++;
        }
      }

      //   for (int i = 0; i < n; i++) {
      //     if (!visited[i]) {
      //       bfsTopoSort(adj, i, visited, inDegree, result);
      //     }
      //   }

      // kahn's algorithm should run only once
      bfsTopoSort(adj, visited, inDegree, result);

      return result;
    }
};