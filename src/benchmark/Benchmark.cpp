#include "../../include/benchmark/Benchmark.hpp"
#include "../../include/algorithms/BFS.hpp"
#include "../../include/algorithms/Dijkstra.hpp"
#include "../../include/algorithms/AStar.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>

using namespace std;
using namespace chrono;

void Benchmark::compare(Graph& g,int src,int dest){

    auto run = [&](auto func){

        auto start = high_resolution_clock::now();
        PathResult res = func(g,src,dest);
        auto end = high_resolution_clock::now();

        double time =
            duration<double,milli>(end-start).count();

        return pair<PathResult,double>{res,time};
    };

    auto [bfsRes,bfsTime] = run(BFS::findPath);
    auto [dijRes,dijTime] = run(Dijkstra::findPath);
    auto [astRes,astTime] = run(AStar::findPath);

    cout << left
         << setw(12) << "Algorithm"
         << setw(15) << "Time(ms)"
         << setw(15) << "Visited"
         << setw(15) << "Cost"
         << "\n";

    cout << string(55,'-') << "\n";

    cout << setw(12) << "BFS"
         << setw(15) << bfsTime
         << setw(15) << bfsRes.nodesVisited
         << setw(15) << bfsRes.cost
         << "\n";

    cout << setw(12) << "Dijkstra"
         << setw(15) << dijTime
         << setw(15) << dijRes.nodesVisited
         << setw(15) << dijRes.cost
         << "\n";

    cout << setw(12) << "A*"
         << setw(15) << astTime
         << setw(15) << astRes.nodesVisited
         << setw(15) << astRes.cost
         << "\n";
}