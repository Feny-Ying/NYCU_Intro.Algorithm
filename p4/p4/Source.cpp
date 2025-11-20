#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

int findGirth(int n, int m, vector<pair<int, int>>& edges) {
    
    vector<vector<int>> adj(n + 1);
    for (auto& edge : edges) {
        int u = edge.first, v = edge.second;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int girth = INT_MAX;

    
    auto bfs = [&](int start) {
        vector<int> dist(n + 1, -1); 
        vector<int> parent(n + 1, -1);  
        dist[start] = 0;

        queue<int> q;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (dist[v] == -1) { 
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    q.push(v);
                }
                else if (parent[u] != v) {  
                 
                    int cycleLength = dist[u] + dist[v] + 1;
                    girth = min(girth, cycleLength);
                }
            }
        }
    };


    for (int i = 1; i <= n; i++) {
        bfs(i);
    }

    return girth == INT_MAX ? -1 : girth;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].first >> edges[i].second;
    }

    int result = findGirth(n, m, edges);
    cout << result << endl;

    return 0;
}
