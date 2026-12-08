#include "../../include/utils/Haversine.hpp"

double Haversine::distance(double lat1,double lon1,
                           double lat2,double lon2){

    constexpr double PI = 3.14159265358979323846;
    constexpr double R = 6371.0;

    lat1 *= PI/180.0;
    lon1 *= PI/180.0;
    lat2 *= PI/180.0;
    lon2 *= PI/180.0;

    double dLat = lat2-lat1;
    double dLon = lon2-lon1;

    double a =
        sin(dLat/2)*sin(dLat/2) +
        cos(lat1)*cos(lat2)*
        sin(dLon/2)*sin(dLon/2);

    return 2*R*asin(sqrt(a));
}