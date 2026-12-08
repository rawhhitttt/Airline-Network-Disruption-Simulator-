#include "../../include/algorithms/BFS.hpp"
#include <queue>
#include <algorithm>

PathResult BFS::findPath(Graph& g,int src,int dest){
    int n = g.airports.size();

    vector<int> parent(n,-1);
    vector<bool> vis(n,false);

    queue<int> q;
    q.push(src);
    vis[src] = true;

    int nodesVisited = 0;

    while(!q.empty()){
        int u = q.front(); q.pop();
        nodesVisited++;

        if(u==dest) break;

        for(auto &e : g.adj[u]){
            int v = e.dest;

            if(vis[v]) continue;

            vis[v] = true;
            parent[v] = u;
            q.push(v);
        }
    }

    PathResult ans;
    ans.nodesVisited = nodesVisited;

    if(!vis[dest]) return ans;

    for(int cur=dest;cur!=-1;cur=parent[cur])
        ans.path.push_back(cur);

    reverse(ans.path.begin(),ans.path.end());

    return ans;
}