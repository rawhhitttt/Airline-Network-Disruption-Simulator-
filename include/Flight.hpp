#pragma once

class Flight{
public:
    int dest;
    double dist, cost;

    Flight(int dest,double dist,double cost)
        : dest(dest), dist(dist), cost(cost) {}
};