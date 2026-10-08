#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;
class Uscity
{
    public:
    string getLat()
    {
        return this->lat;
    }
    string getLon()
    {
        return this->lon;
    }
    string getCity()
    {
        return this->city;
    }
    string getStateId()
    {
        return this->stateId;
    }
    string getStateName()
    {
        return this->stateName;
    }
    string getZcta()
    {
        return this->zcta;
    }
    string getParentZcta()
    {
        return this->parentZcta;
    }
    string getPopulation()
    {
        return this->population;
    }
    string getDensity()
    {
        return this->density;
    }
    string getCountyFlips()
    {
        return this->countyFlips;
    }
    string getCountyName()
    {
        return this->countyName;
    }
    string getCountyNamesAll()
    {
        return this->countyNamesAll;
    }
    string getCountyFlipsAll()
    {
        return this->countyFlipsAll;
    }
    string getCountyWeights()
    {
        return this->countyWeights;
    }
    string getImprecise()
    {
        return this->imprecise;
    }
    string getMilitary()
    {
        return this->military;
    }
    string getTimezones()
    {
        return this->timezone;
    }

    void setLat(string lat)
    {
        this->lat = lat;
    }
    void setLon(string lon)
    {
        this->lon = lon;
    }
    void setCity(string city)
    {
        this->city = city;
    }
    void setStateId(string stateId)
    {
        this->stateId = stateId;
    }
    void setStateName(string stateName)
    {
        this->stateName = stateName;
    }
    void setZcta(string zcta)
    {
        this->zcta = zcta;
    }
    void setParentZcta(string parentZcta)
    {
        this->parentZcta = parentZcta;
    }
    void setPopulation(string population)
    {
        this->population = population;
    }
    void setDensity(string density)
    {
        this->density = density;
    }
    void setCountyFlips(string countyFlips)
    {
        this->countyFlips = countyFlips;
    }
    void setCountyName(string countyName)
    {
        this->countyName = countyName;
    }
    void setCountyNamesAll(string countyNamesAll)
    {
        this->countyNamesAll = countyNamesAll;
    }
    void setCountyFlipsALl(string countyFlipsAll)
    {
        this->countyFlipsAll = countyFlipsAll;
    }
    void setCountyWeights(string countyWeights)
    {
        this->countyWeights = countyWeights;
    }
    void setImprecise(string imprecise)
    {
        this->imprecise = imprecise;
    }
    void setMilitary(string military)
    {
        this->military = military;
    }
    void setTimezone(string timezone)
    {
        this->timezone = timezone;
    }

    private:
        string lat;
        string lon;
        string city;
        string stateId;
        string stateName;
        string zcta;
        string parentZcta;
        string population;
        string density;
        string countyFlips;
        string countyName;
        string countyNamesAll;
        string countyFlipsAll;
        string countyWeights;
        string imprecise;
        string military;
        string timezone;
};