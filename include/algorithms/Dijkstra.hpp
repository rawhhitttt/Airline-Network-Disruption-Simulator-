#pragma once
#include "../Graph.hpp"
#include "../PathResult.hpp"

class Dijkstra{
public:
    static PathResult findPath(Graph& g,int src,int dest);
};