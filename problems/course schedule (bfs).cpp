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