#include "../../include/utils/CSVLoader.hpp"

#include <fstream>
#include <sstream>

using namespace std;

void CSVLoader::loadAirports(Graph& g,const string& file){

    ifstream fin(file);
    string line;

    getline(fin,line); // skip header

    while(getline(fin,line)){

        stringstream ss(line);

        int id;
        string code,city,temp;
        double lat,lon;

        getline(ss,temp,',');
        id = stoi(temp);

        getline(ss,code,',');
        getline(ss,city,',');

        getline(ss,temp,',');
        lat = stod(temp);

        getline(ss,temp,',');
        lon = stod(temp);

        g.addAirport({id,code,city,lat,lon});
    }
}

void CSVLoader::loadFlights(Graph& g,const string& file){

    ifstream fin(file);
    string line;

    getline(fin,line); // skip header

    while(getline(fin,line)){

        stringstream ss(line);
        string temp;

        int src,dest;
        double dist,cost;

        getline(ss,temp,',');
        src = stoi(temp);

        getline(ss,temp,',');
        dest = stoi(temp);

        getline(ss,temp,',');
        dist = stod(temp);

        getline(ss,temp,',');
        cost = stod(temp);

        g.addFlight(src,dest,dist,cost);
    }
}