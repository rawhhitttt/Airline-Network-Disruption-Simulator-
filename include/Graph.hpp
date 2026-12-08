#pragma once
#include <vector>
#include <unordered_map>

#include "Airport.hpp"
#include "Flight.hpp"

using namespace std;

class Graph{
public:
    vector<Airport> airports;
    vector<vector<Flight>> adj;
    unordered_map<string,int> codeToId;

    void addAirport(const Airport& a){
        airports.push_back(a);
        adj.emplace_back();
        codeToId[a.code] = a.id;
    }

    void addFlight(int u,int v,double dist,double cost){
        adj[u].emplace_back(v,dist,cost);
    }

    int getId(const string& code){
        return codeToId[code];
    }
};