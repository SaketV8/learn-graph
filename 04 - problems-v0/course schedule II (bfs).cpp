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