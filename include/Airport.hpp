#pragma once
#include <string>
using namespace std;

class Airport{
public:
    int id;
    string code, city;
    double lat, lon;

    Airport(int id,string code,string city,double lat=0,double lon=0)
        : id(id), code(code), city(city), lat(lat), lon(lon) {}
};