// https://cses.fi/problemset/task/1667

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;
using vvi = vector<vi>;
using vvl = vector<vl>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

const int mod = 1e9 + 7;
const int INF = 1e9;

// starter template for competitive programming platforms like Codeforces, AtCoder, etc.
void bfsTraversal(vvi &adj, int u, vi &visited, vi &parent) {
    queue<int> que;
    que.push(u);
    visited[u] = true;
    
    while(!que.empty()) {
        int u = que.front();
        que.pop();

        for(int &v: adj[u]) {
            if(!visited[v]) {
                que.push(v);
                visited[v] = true;
                parent[v] = u;
            }
        }
    }
}

void getPath(int src, int dest, vi &parent, vi &result) {
    if(src == dest) {
        result.push_back(dest + 1);
        return;
    }

    getPath(src, parent[dest], parent, result);
    // printing 1 based
    result.push_back(dest + 1);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // let's go

    int n, m;
    cin >> n >> m;

    vvi adj(n);

    for(int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        // u - 1 or v - 1 is for zero based idx
        adj[u - 1].push_back(v - 1);
        adj[v - 1].push_back(u - 1);
    }

    vi visited(n, false);

    // for getting the shortest path
    vi parent(n, -1);

    vi result;

    // bfs
    bfsTraversal(adj, 0, visited, parent);

    // impossible check
    if(!visited[n - 1]) {
        cout << "IMPOSSIBLE";
        return 0;
    }
    getPath(0, n-1, parent, result);
    
    cout << result.size() << "\n";

    for(int i : result) {
        cout << i << " ";
    }

    return 0;
}
