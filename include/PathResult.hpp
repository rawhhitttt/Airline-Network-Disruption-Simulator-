#pragma once
#include <vector>
using namespace std;

class PathResult{
public:
    vector<int> path;
    double cost = 0;
    int nodesVisited = 0;
};