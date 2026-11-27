class Solution {
public:
    int largestPathValue(string colors, vector<vector<int>>& edges) {
        int n = colors.size();
        vector<vector<int>> adj(n);
        vector<int> indegree(n, 0);
        
        // Build adjacency list and compute in-degrees
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            indegree[edge[1]]++;
        }
        
        // dp[u][c] = max count of color 'c' in any path ending at node 'u'
        vector<vector<int>> dp(n, vector<int>(26, 0));
        queue<int> q;
        
        // Initialize queue with all nodes having 0 in-degree
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        int visited = 0;
        int maxColorValue = 0;
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            visited++;
            
            // Increment count for the current node's own color
            int colorIdx = colors[u] - 'a';
            dp[u][colorIdx]++;
            maxColorValue = max(maxColorValue, dp[u][colorIdx]);
            
            // Propagate color counts to all outgoing neighbors
            for (int v : adj[u]) {
                for (int c = 0; c < 26; c++) {
                    dp[v][c] = max(dp[v][c], dp[u][c]);
                }
                
                // Decrease in-degree and push if all dependencies are resolved
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // If not all nodes were visited, a cycle exists in the graph
        return visited == n ? maxColorValue : -1;

    }
};