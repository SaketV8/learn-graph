// https://cses.fi/problemset/task/1669/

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

int start_n, end_n;

bool dfsTraversal(vvi &adj, int u, vi &visited, vi &parent) {
    visited[u] = true;

    for(int &v: adj[u]) {
        if(!visited[v]) {
            parent[v] = u;
            if(dfsTraversal(adj, v, visited, parent)) {
                return true;
            }
        } else if(parent[u] != v) {
            end_n = u;
            start_n = v;
            return true;
        }
    }

    return false;
}

bool traverse_all(vvi &adj, vi &visited, vi &parent, int n) {
    for(int i = 1; i < n + 1; i++) {
        if(!visited[i]) {
            if(dfsTraversal(adj, i, visited, parent)) {
                return true;
            }
        }
    }

    return false;
}

void printPath(int src, int dest, vi &parent, vi &result) {
    if(src == dest) {
        result.push_back(dest);
        return;
    }
    
    printPath(src, parent[dest], parent, result);
    result.push_back(dest);
    return;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // let's go

    int n, m;
    cin >> n >> m;

    vvi adj(n+1);
    
    for(int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        // u - 1 or v - 1 is for zero based idx
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    
    vi visited(n + 1, false);
    vi parent(n + 1, -1);

    if(!traverse_all(adj, visited, parent, n)) {
        cout << "IMPOSSIBLE";
        return 0;
    }

    // otherwise print the solution
    vi result;

    // result.push_back(end_n); // output need this
    // while(start_n != end_n) {
    //     result.push_back(parent[end_n]);
    //     end_n = parent[end_n];
    // }
    // result.push_back(result.front()); // output need this

    // print using recursion
    result.push_back(end_n); // need in the answer
    printPath(start_n, end_n, parent, result);

    cout << result.size() << "\n";
    for(int node : result) {
        cout << node << " ";
    }

    return 0;
}
