#pragma once
#include <cmath>

class Haversine{
public:
    static double distance(double lat1,double lon1,
                           double lat2,double lon2);
};