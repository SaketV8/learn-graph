# 🌸 Recursion Practice

## 📂 01 - DFS and BFS on Graphs

<details>
<summary>📄 bfs-of-graph.cpp</summary>


<h3 align="center"> ⚡ bfs-of-graph.cpp </h3>

```cpp
// https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1

class Solution {
  public:
  
    using vi = vector<int>;
    using vvi = vector<vi>;
    using vb = vector<bool>;
    
    
    // implemented using queue
    void bfsOfGraph(vvi &adj, int u, vb &visited, vi &result) {
        queue<int> que;
        
        que.push(u); // put in queue and mark it visited
        visited[u] = true;
        result.push_back(u);
        
        // now, bfs code
        while(!que.empty()) {
            int u = que.front();
            que.pop();
            
            for(auto &v: adj[u]) {
                if(!visited[v]) {
                    que.push(v); // put in queue and mark it visited
                    visited[v] = true;
                    result.push_back(v);
                }
            }
        }
        
    }
        
    vector<int> bfs(vector<vector<int>> &adj) {
        int n = adj.size();
        
        vi result;
        vb visited(n, false);
        
        bfsOfGraph(adj, 0, visited, result);
        return result;
        
    }
};
```
</details>

<details>
<summary>📄 bfs-with-level-of-graph.cpp</summary>


<h3 align="center"> ⚡ bfs-with-level-of-graph.cpp </h3>

```cpp
// https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1

class Solution {
public:

    using vi = vector<int>;
    using vvi = vector<vi>;
    using vb = vector<bool>;

    // implemented using queue
    void bfsOfGraph(vvi &adj, int u, vb &visited, vvi &result) {

        queue<int> que;

        que.push(u);
        visited[u] = true;

        // now, bfs code
        while(!que.empty()) {

            int size = que.size();

            vi level;

            // traverse all nodes of current level
            for(int i = 0; i < size; i++) {

                int u = que.front();
                que.pop();

                level.push_back(u);

                for(auto &v : adj[u]) {

                    if(!visited[v]) {

                        que.push(v);
                        visited[v] = true;

                    }
                }
            }

            result.push_back(level);
        }
    }

    vector<vector<int>> bfs(vector<vector<int>> &adj) {

        int n = adj.size();

        vvi result;
        vb visited(n, false);

        bfsOfGraph(adj, 0, visited, result);

        return result;
    }
};


/////////////////////////////////////////////////
// count the level
/////////////////////////////////////////////////

class Solution {
public:

    using vi = vector<int>;
    using vvi = vector<vi>;
    using vb = vector<bool>;

    // implemented using queue
    int bfsOfGraph(vvi &adj, int u, vb &visited) {

        queue<int> que;

        que.push(u);
        visited[u] = true;

        int level = 0;

        while(!que.empty()) {

            int size = que.size();

            // process current level
            for(int i = 0; i < size; i++) {

                int u = que.front();
                que.pop();

                for(auto &v : adj[u]) {

                    if(!visited[v]) {

                        que.push(v);
                        visited[v] = true;

                    }
                }
            }

            level++;
        }

        return level;
    }

    int bfs(vector<vector<int>> &adj) {

        int n = adj.size();

        vb visited(n, false);

        return bfsOfGraph(adj, 0, visited);
    }
};
```
</details>

<details>
<summary>📄 dfs-of-graph.cpp</summary>


<h3 align="center"> ⚡ dfs-of-graph.cpp </h3>

```cpp
// https://www.geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1

class Solution {
  public:
  
    using vi = vector<int>;
    using vvi = vector<vi>;
    using vb = vector<bool>;
    
    void dfsOfGraph(vvi& adj, int u, vb &visited, vi &result) {
        if(visited[u]) {
            return;
        }
        
        visited[u] = true;
        
        result.push_back(u);
        
        for(int &v: adj[u]) {
            if(!visited[v]) {
                dfsOfGraph(adj, v, visited, result);
            }
        }
    }
    
    vector<int> dfs(vector<vector<int>>& adj) {
        int n = adj.size();
        
        vi result;
        vb visited(n, false);
        
        dfsOfGraph(adj, 0, visited, result);
        
        return result;
    }
};
```
</details>

## 📂 02 - Cycle Detection in Graph

<details>
<summary>📄 directed graph cycle bfs (Kahn's Algorithm).cpp</summary>


<h3 align="center"> ⚡ directed graph cycle bfs (Kahn's Algorithm).cpp </h3>

```cpp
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
```
</details>

<details>
<summary>📄 directed graph cycle dfs.cpp</summary>


<h3 align="center"> ⚡ directed graph cycle dfs.cpp </h3>

```cpp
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
    
    bool cycleDfs(vvi &adj, int u, vi &visited, vi &isRecursionPath) {
        
        visited[u] = true;
        isRecursionPath[u] = true;
        
        for(int &v: adj[u]) {
            if(!visited[v]) {
                if(cycleDfs(adj, v, visited, isRecursionPath)) return true;
            } else if(isRecursionPath[v]) {
                return true;
            }
        }
        
        // back track
        isRecursionPath[u] = false;
        
        return false;
    }
    
    bool isCyclic(vector<vector<int>> &adj) {
      // code here
      int n = adj.size();
      
      vi visited(n, false);
      
      vi isRecursionPath(n, false);
      
      for(int i = 0; i < n; i++) {
          if(!visited[i]) {
              if(cycleDfs(adj, i, visited, isRecursionPath)) return true;
          }
      }
      
      return false;
    }
};
```
</details>

<details>
<summary>📄 undirected graph cycle bfs.cpp</summary>


<h3 align="center"> ⚡ undirected graph cycle bfs.cpp </h3>

```cpp
// https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1


class Solution {
  public:
    using vi = vector<int>;
    using vvi = vector<vi>;
    

    bool solve(vvi &adj, int u, vi &visited, vi &parent) {
        // using dfs traversal
        queue<int> que;
        
        que.push(u);
        visited[u] = true;
        // set the parent of start node as -1
        parent[u] = -1;
        
        
        while(!que.empty()) {
            int u = que.front();
            que.pop();
            
            for(int &v: adj[u]) {
                // check for cycle
            
                // bfs traversal
                if(!visited[v]) {
                    que.push(v);
                    visited[v] = true;
                    parent[v] = u;
                } else if(parent[u] != v) return true;
            }
            
        }
        
        return false;
    }
    
    bool isCycle(vector<vector<int>>& adj) {
        // Code here
        // we have to track the parent along with
        // thr visited node to check for cycle
        
        // case for cycle -
        // node visted and that node is not parent of current node
        int n = adj.size();
        
        vi visited(n, false);
        
        vi parent(n, -1);
        
        //bool res = solve(adj, 0, visited, parent);
        
        // return res;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                if (solve(adj, i, visited, parent))
                    return true;
            }
        }
        return false;
        
    }
};
```
</details>

<details>
<summary>📄 undirected graph cycle dfs.cpp</summary>


<h3 align="center"> ⚡ undirected graph cycle dfs.cpp </h3>

```cpp
// https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1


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
    // Algorithm:
    
    // 1. Start DFS from an unvisited node.
    // 2. Mark the current node as visited.
    // 3. Visit all its neighbours one by one.
    // 4. If a neighbour is not visited:
    //  - Make the current node its parent.
    //  - Recursively call DFS on that neighbour.
    // 5. If a neighbour is already visited:
    //  - Check whether that neighbour is the current node's parent.
    //  - If it is the parent, ignore it.
    //  - Otherwise, a cycle exists.
    // 6. Repeat DFS from every unvisited node because the graph might be disconnected.
    
    // faith bfs(...) ==> for given v it visit the node from u and mark it visted
    // and check for cycle in the exploration
    //
    //
    // expectation ==> now bfs(u) 
    // mark visted[u] = true, iterate all neighbour of u
    // if unvisted explore it
    // if visited then check if it is parent
    // and detect cycle
    bool bfs(vvi &adj, int u, vi &visited, vi &parent) {

      visited[u] = true;

      for (int &v : adj[u]) {
        if (!visited[v]) {

          // parent[child] = parent
          parent[v] = u;
          
          if(bfs(adj, v, visited, parent)) return true;
        
        // checking if the child of current node is parent of 
        // current node or not
        } else if (parent[u] != v) {
          return true;
        }
      }

      return false;
    }

    bool isCycle(vector<vector<int>> &adj) {
      // Code here
      // using the dfs

      int n = adj.size();

      vi visited(n, false);
      vi parent(n, -1);

      for (int i = 0; i < n; i++) {
        if (!visited[i]) {
          if (bfs(adj, i, visited, parent))
            return true;
        }
      }

      return false;
    }
};

// case for cycle
// visited & parent ==> okay
// visited but not parent ==> not okay ==> cycle
```
</details>

## 📂 03 - Topological Sort (DAG)

<details>
<summary>📄 topo sort bfs (Kahn's Algorithm).cpp</summary>


<h3 align="center"> ⚡ topo sort bfs (Kahn's Algorithm).cpp </h3>

```cpp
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
```
</details>

<details>
<summary>📄 topo sort dfs (stack based).cpp</summary>


<h3 align="center"> ⚡ topo sort dfs (stack based).cpp </h3>

```cpp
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
```
</details>

## 📂 04 - problems-v0

<details>
<summary>📄 course schedule (bfs).cpp</summary>


<h3 align="center"> ⚡ course schedule (bfs).cpp </h3>

```cpp
// https://leetcode.com/problems/course-schedule/

class Solution {
public:
    using vi = vector<int>;
    using vvi = vector<vi>;

    int n = 0;
    bool bfsTopoSort(vvi& adj, vi& indegree) {
        int completed_course = 0;

        queue<int> que;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                que.push(i);
                completed_course++; // push and count it 
            }
        }

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            

            for (int& v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    que.push(v); 
                    completed_course++; // push and count it 
                }
            }
        }

        return completed_course == n;
    }
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // main crux
        // agar hm topological sort nikal paye
        // iska matlab ye ki isme cycle nahi rha hoga
        // and hame sare course ek topo sort order me mil jayenge
        // means graph should be DAG

        n = numCourses;

        vvi adj(numCourses);

        for (vi& pair : prerequisites) {
            // [ai, bi] indicates that you must take course bi first if you want
            // to take course ai.
            int v = pair[0];
            int u = pair[1];

            // course 1 require to take course 0. for [0, 1]
            adj[u].push_back(v);
        }

        // using bfs and indegree method (kahn's algorithm)
        vi indegree(numCourses);

        for (int u = 0; u < n; u++) {
            for (int& v : adj[u]) {
                indegree[v]++;
            }
        }

        return bfsTopoSort(adj, indegree);
    }
};

// need to learn about cycle detection and DAG and Topological SOrting in graph
```
</details>

<details>
<summary>📄 course schedule II (bfs).cpp</summary>


<h3 align="center"> ⚡ course schedule II (bfs).cpp </h3>

```cpp
// https://leetcode.com/problems/course-schedule-ii/

class Solution {
public:
    using vi = vector<int>;
    using vvi = vector<vi>;

    int n = 0;
    bool bfsTopoSort(vvi& adj, vi& indegree, vi& result) {
        int completed_course = 0;
        queue<int> que;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                que.push(i);

                // push in que and put in result array
                result.push_back(i);
                completed_course++;
            }
        }

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            for (int& v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    
                    // push in que and put in result array
                    que.push(v);
                    result.push_back(v); 
                    completed_course++;
                }
            }
        }

        return completed_course == n;
    }
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // main crux
        // agar hm topological sort nikal paye
        // iska matlab ye ki isme cycle nahi rha hoga
        // and hame sare course ek topo sort order me mil jayenge
        // means graph should be DAG
        // store that in res array while travsering

        n = numCourses;

        vvi adj(numCourses);

        for (vi& pair : prerequisites) {
            // [ai, bi] indicates that you must take course bi first if you want
            // to take course ai.
            int v = pair[0];
            int u = pair[1];

            // course 1 require to take course 0. for [0, 1]
            adj[u].push_back(v);
        }

        // using bfs and indegree method (kahn's algorithm)
        vi indegree(numCourses);
        vi result;

        for (int u = 0; u < n; u++) {
            for (int& v : adj[u]) {
                indegree[v]++;
            }
        }

        if(bfsTopoSort(adj, indegree, result)) return result;

        // if not DAG then return empty array
        return {};
    }
};



///////////////////////////////////////////////////////////////////////////////
// method 2
///////////////////////////////////////////////////////////////////////////////

class Solution {
public:
    using vi = vector<int>;
    using vvi = vector<vi>;

    int n = 0;
    bool bfsTopoSort(vvi& adj, vi& indegree, vi& result) {
        int completed_course = 0;
        queue<int> que;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                que.push(i);

                // push in que and put in result array
                // result.push_back(i); // already pushing each u, so no need here
                // we will push when we pop u
                completed_course++;
            }
        }

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            result.push_back(u);

            for (int& v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) {

                    // push in que and put in result array
                    que.push(v);
                    completed_course++;
                }
            }
        }

        return completed_course == n;
    }
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // main crux
        // agar hm topological sort nikal paye
        // iska matlab ye ki isme cycle nahi rha hoga
        // and hame sare course ek topo sort order me mil jayenge
        // means graph should be DAG
        // store that in res array while travsering

        n = numCourses;

        vvi adj(numCourses);

        for (vi& pair : prerequisites) {
            // [ai, bi] indicates that you must take course bi first if you want
            // to take course ai.
            int v = pair[0];
            int u = pair[1];

            // course 1 require to take course 0. for [0, 1]
            adj[u].push_back(v);
        }

        // using bfs and indegree method (kahn's algorithm)
        vi indegree(numCourses);
        vi result;

        for (int u = 0; u < n; u++) {
            for (int& v : adj[u]) {
                indegree[v]++;
            }
        }

        if (bfsTopoSort(adj, indegree, result))
            return result;

        // if not DAG then return empty array
        return {};
    }
};
```
</details>

<details>
<summary>📄 number of provinces (bfs).cpp</summary>


<h3 align="center"> ⚡ number of provinces (bfs).cpp </h3>

```cpp
// https://leetcode.com/problems/number-of-provinces/
// https://www.geeksforgeeks.org/problems/number-of-provinces/1

class Solution {
public:
    // without using the adj list
    void bfs(vector<vector<int>>& isConnected, int u, vector<int>& visited) {
        queue<int> que;
        que.push(u);

        visited[u] = true;

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            for (int col = 0; col < isConnected.size(); col++) {
                if (!visited[col] && isConnected[u][col]) {
                    que.push(col);
                    visited[col] = true;
                }
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        // without using the adj list

        int n = isConnected.size();

        vector<int> visited(n, false);

        int count = 0;

        // now bfs with count for each provinces
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                bfs(isConnected, i, visited);
                count++;
            }
        }

        return count;
    }
};
```
</details>

<details>
<summary>📄 number of provinces (dfs).cpp</summary>


<h3 align="center"> ⚡ number of provinces (dfs).cpp </h3>

```cpp
// https://leetcode.com/problems/number-of-provinces/
// https://www.geeksforgeeks.org/problems/number-of-provinces/1

class Solution {
public:

    // without using the adj list
    void dfs(vector<vector<int>> &isConnected, int u, vector<int> &visited) {
        if(visited[u]) return;

        visited[u] = true;

        for(int col = 0 ; col < isConnected.size(); col++) {
            // isConnected[i][col] == 1 ---> represents connected node 
            if(!visited[col] && isConnected[u][col] == 1) {
                dfs(isConnected, col, visited);
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        // without using the adj list

        int n = isConnected.size();

        vector<int> visited(n, false);

        int count = 0;

        // now dfs with count for each provinces
        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                dfs(isConnected, i, visited);
                count++;
            }
        }

        return count;
    }
};



/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

class Solution {
public:

    void dfs(vector<vector<int>> &adj, int u, vector<int> &visited) {
        if(visited[u]) return;

        visited[u] = true;

        for(int &v: adj[u]) {
            if(!visited[v]) {
                dfs(adj, v, visited);
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        // adj list out of the given matrix

        int n = isConnected.size();

        vector<vector<int>> adj(n);

        vector<int> visited(n, false);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (isConnected[i][j] == 1) {
                    adj[i].push_back(j);
                }
            }
        }

        int count = 0;

        // now dfs with count for each provinces
        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                dfs(adj, i, visited);
                count++;
            }
        }

        return count;
    }
};
```
</details>

## 📂 05 - problems-v1

<details>
<summary>📄 all ancestors of a node in DAG (dfs).cpp</summary>


<h3 align="center"> ⚡ all ancestors of a node in DAG (dfs).cpp </h3>

```cpp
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
```
</details>

<details>
<summary>📄 find eventual safe states (bfs).cpp</summary>


<h3 align="center"> ⚡ find eventual safe states (bfs).cpp </h3>

```cpp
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
```
</details>

<details>
<summary>📄 find eventual safe states (dfs).cpp</summary>


<h3 align="center"> ⚡ find eventual safe states (dfs).cpp </h3>

```cpp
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
```
</details>

<details>
<summary>📄 is graph bipartite (bfs).cpp</summary>


<h3 align="center"> ⚡ is graph bipartite (bfs).cpp </h3>

```cpp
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
```
</details>

<details>
<summary>📄 is graph bipartite (dfs).cpp</summary>


<h3 align="center"> ⚡ is graph bipartite (dfs).cpp </h3>

```cpp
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
```
</details>

## 📂 06 - problems-v3

<details>
<summary>📄 message route (CSES) (bfs).cpp</summary>


<h3 align="center"> ⚡ message route (CSES) (bfs).cpp </h3>

```cpp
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

```
</details>

<details>
<summary>📄 round trip (CSES) [cycle, retrieval, undirected] (dfs).cpp</summary>


<h3 align="center"> ⚡ round trip (CSES) [cycle, retrieval, undirected] (dfs).cpp </h3>

```cpp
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

```
</details>

