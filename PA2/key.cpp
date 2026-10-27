#include "key.hpp"

int Key::getZipcode()
{
    return this->zipcode;
}

void Key::setZipcode(int zipcode)
{
    this->zipcode = zipcode;
}

Uscity Key::getValue()
{
    return this->value;
}

bool Key::parseLine(std::ifstream& file)
{
    string line = ""; //stores the uscity values

    string buffer = ""; // for "" and ,

    string zip = ""; //stores the zip

    getline(file,line);

    if(!file)
    {
        return false;
    }

    stringstream ss(line);
    
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    setZipcode(stoi(zip));
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setLat(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setLon(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setCity(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setStateId(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setStateName(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setZcta(zip);
    getline(ss,zip,'"');
    getline(ss,zip,'"');
    value.setParentZcta(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setPopulation(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setDensity(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setCountyFlips(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setCountyName(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setCountyWeights(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setCountyNamesAll(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setCountyFlipsALl(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setImprecise(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setMilitary(zip);
    getline(ss,zip,'"'); 
    getline(ss,zip,'"');
    value.setTimezone(zip);

    return true;
}