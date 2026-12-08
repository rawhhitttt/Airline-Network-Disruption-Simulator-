#pragma once
#include "../Graph.hpp"
#include <string>

class CSVLoader{
public:
    static void loadAirports(Graph& g,const std::string& file);
    static void loadFlights(Graph& g,const std::string& file);
};