#include "../../include/algorithms/Dijkstra.hpp"
#include <queue>
#include <algorithm>

using P = pair<double,int>;

PathResult Dijkstra::findPath(Graph& g,int src,int dest){
    int n = g.airports.size();

    vector<double> dist(n,1e18);
    vector<int> parent(n,-1);

    priority_queue<P,vector<P>,greater<P>> pq;

    dist[src] = 0;
    pq.push({0,src});

    int nodesVisited = 0;

    while(!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();

        if(d > dist[u]) continue;

        nodesVisited++;

        if(u == dest) break;

        for(auto &e : g.adj[u]){
            int v = e.dest;

            if(dist[v] > dist[u] + e.dist){
                dist[v] = dist[u] + e.dist;
                parent[v] = u;
                pq.push({dist[v],v});
            }
        }
    }

    PathResult ans;

    if(dist[dest] == 1e18) return ans;

    ans.cost = dist[dest];
    ans.nodesVisited = nodesVisited;

    for(int cur=dest;cur!=-1;cur=parent[cur])
        ans.path.push_back(cur);

    reverse(ans.path.begin(),ans.path.end());

    return ans;
    
}