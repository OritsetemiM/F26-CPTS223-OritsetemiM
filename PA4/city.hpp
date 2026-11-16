#include <iostream>
#include <string>

using namespace std;


class City
{
    public:
    City()
    {
        cityName = "";
        country = "";
        cityPopulation = 0;
        latitude = 0.0;

    }
    void setCityName(string cityName)
    {
        this->cityName = cityName;
    }

    void setCountry(string country)
    {
        this->country = country;
    }

    void setCityPopulation(int cityPopulation)
    {
        this->cityPopulation = cityPopulation;
    }
    
    void setLatitude(double latitude)
    {
        this->latitude = latitude;
    }

    int getPopulation() const
    {
        return this->cityPopulation;
    }

    double getLatitude() const
    {
        return this->latitude;
    }

    string getCityName() const
    {
        return this->cityName;
    }
    string getCountry()
    {
        return this->country;
    }

    private:
    string cityName;
    string country;
    int cityPopulation;
    double latitude;
};
