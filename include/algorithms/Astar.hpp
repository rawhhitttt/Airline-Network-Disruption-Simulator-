#pragma once
#include "../Graph.hpp"
#include "../PathResult.hpp"

class AStar{
public:
    static PathResult findPath(Graph& g,int src,int dest);
private:
    static double heuristic(const Airport& a,const Airport& b);
};