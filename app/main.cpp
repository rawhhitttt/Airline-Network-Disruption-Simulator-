#include "../include/utils/DataGenerator.hpp"
#include "../include/benchmark/Benchmark.hpp"

int main(){

    Graph g = DataGenerator::generate(1000,569);

    Benchmark::compare(g,0,999);

    return 0;
}