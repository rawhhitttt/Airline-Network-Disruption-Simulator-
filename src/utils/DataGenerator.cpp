#include "../../include/utils/DataGenerator.hpp"
#include "../../include/utils/Haversine.hpp"

#include <algorithm>
#include <cstdlib>
#include <ctime>

Graph DataGenerator::generate(int airports,int k){

    Graph g;

    srand(time(nullptr));

    for(int i=0;i<airports;i++){

        double lat = (rand()%9000)/100.0;
        double lon = (rand()%18000)/100.0;

        g.addAirport({
            i,
            "A"+to_string(i),
            "City"+to_string(i),
            lat,
            lon
        });
    }

    for(int u=0;u<airports;u++){

        vector<pair<double,int>> neigh;

        for(int v=0;v<airports;v++){

            if(u==v) continue;

            double dist = Haversine::distance(
                g.airports[u].lat,
                g.airports[u].lon,
                g.airports[v].lat,
                g.airports[v].lon
            );

            neigh.push_back({dist,v});
        }

        sort(neigh.begin(),neigh.end());

        for(int i=0;i<k;i++){

            int v = neigh[i].second;
            double dist = neigh[i].first;

            g.addFlight(u,v,dist,dist*4);
        }
    }

    return g;
}