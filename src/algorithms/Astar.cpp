#include "../../include/algorithms/AStar.hpp"
#include "../../include/utils/Haversine.hpp"

#include <queue>
#include <algorithm>

using P = pair<double,int>;

double AStar::heuristic(const Airport& a,const Airport& b){
    return Haversine::distance(
        a.lat,a.lon,
        b.lat,b.lon
    );
}

PathResult AStar::findPath(Graph& g,int src,int dest){

    int n = g.airports.size();

    vector<double> gCost(n,1e18);
    vector<int> parent(n,-1);

    priority_queue<P,vector<P>,greater<P>> pq;

    gCost[src] = 0;
    pq.push({0,src});

    int nodesVisited = 0;

    while(!pq.empty()){

        auto [f,u] = pq.top();
        pq.pop();

        nodesVisited++;

        if(u==dest) break;

        for(auto &e : g.adj[u]){

            int v = e.dest;

            double tentative = gCost[u] + e.dist;

            if(tentative < gCost[v]){

                gCost[v] = tentative;
                parent[v] = u;

                double h = heuristic(
                    g.airports[v],
                    g.airports[dest]
                );

                pq.push({tentative+h,v});
            }
        }
    }

    PathResult ans;

    if(gCost[dest] == 1e18)
        return ans;

    ans.cost = gCost[dest];
    ans.nodesVisited = nodesVisited;

    for(int cur=dest;cur!=-1;cur=parent[cur])
        ans.path.push_back(cur);

    reverse(ans.path.begin(),ans.path.end());

    return ans;
}