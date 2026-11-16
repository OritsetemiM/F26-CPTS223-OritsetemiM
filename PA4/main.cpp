#include <iostream>
#include <sstream>
#include <string>
#include <fstream>

using namespace std;
#include "timer.h"
#include "city.hpp"
#include "shellSort.hpp"
#include "quickSort.hpp"

// Name of the data file, read from the folder you run the program in.
const std::string kDataFile = "worldcities.csv";
//conparrators
bool sortByPopulation(const City& a, const City& b)
{
  return a.getPopulation() > b.getPopulation();
}

bool sortByName(const City& a, const City& b)
{
    return a.getCityName() > b.getCityName();
}

bool sortByLat(const City& a, const City& b)
{
    return a.getLatitude() > b.getLatitude();
}

// Prints the list of supported commands.
void PrintHelp() {
  std::cout << "Supported list of commands:\n"
            << "  quickSort population | city | latitude\n"
            << "  shellSort population | city | latitude\n"
            << "  :help\n"
            << "  :quit\n";
}

// Runs once before the REPL starts. Load kDataFile here.
void Bootstrap(std::vector<City>& Cityz)
{
  string line = "";
  //   - open kDataFile and read it line by line, skipping the header row
  std::ifstream file(kDataFile);
  getline(file, line);
  while(getline(file,line))
  {
    stringstream ss(line);
    City cities;
    getline(ss, line, ',');
    cities.setCityName(line);

    getline(ss, line, ',');

    getline(ss, line, ',');
    cities.setLatitude(atof(line.c_str()));

    getline(ss, line, ',');

    getline(ss, line, ',');
    cities.setCountry(line);

    getline(ss, line, ',');

    getline(ss, line, ',');
    cities.setCityPopulation(atoi(line.c_str()));

    Cityz.push_back(cities);
  }
}

// Carries out one command. command is the first word of the line;
// argument is the rest of the line (for example "population").
void EvalCommand(const std::string& command, const std::string& argument, std::vector<City>& Citys) {
  if (command == ":help") {
    PrintHelp();
  } else if (command == "quickSort") {
    QuickSort<City, bool(*)(const City&, const City &)> quickSort;
    //bool(*)(const City&, const City &) is a pointer to a function
    //that takes two cities and returns a boolean value
    if(argument == "population")
    {
      std::vector<City> sortedCities = Citys;
      Timer timer;
      timer.Start();
      quickSort.quickSort(sortedCities, 0, sortedCities.size() - 1, sortByPopulation);
      timer.Stop();
      for(int i = 0; i < sortedCities.size(); i++)
      {
        cout << i << ". " << sortedCities[i].getCityName() << " " << sortedCities[i].getCountry() << " " << sortedCities[i].getPopulation() << " " << sortedCities[i].getLatitude() << endl;
      }
      cout << "Elapsed time: " << timer.ElapsedMs() << " ms" << endl;
    }
    if(argument == "city")
    {
      std::vector<City> sortedCities = Citys;
      Timer timer;
      timer.Start();
      quickSort.quickSort(sortedCities, 0, sortedCities.size() - 1, sortByName);
      timer.Stop();
      for(int i = 0; i < sortedCities.size(); i++)
      {
        cout << i << ". " << sortedCities[i].getCityName() << " " << sortedCities[i].getCountry() << " " << sortedCities[i].getPopulation() << " " << sortedCities[i].getLatitude() << endl;
      }
      cout << "Elapsed time: " << timer.ElapsedMs() << " ms" << endl;
    }
    if(argument == "latitude")
    {
      std::vector<City> sortedCities = Citys;
      Timer timer;
      timer.Start();
      quickSort.quickSort(sortedCities, 0, sortedCities.size() - 1, sortByLat);
      timer.Stop();
      for(int i = 0; i < sortedCities.size(); i++)
      {
        cout << i << ". " << sortedCities[i].getCityName() << " " << sortedCities[i].getCountry() << " " << sortedCities[i].getPopulation() << " " << sortedCities[i].getLatitude() << endl;
      }
      cout << "Elapsed time: " << timer.ElapsedMs() << " ms" << endl;
    }
  } else if (command == "shellSort") {
    ShellSort<City, bool(*)(const City&, const City &)> shellSort;
    //bool(*)(const City&, const City &) is a pointer to a function
    //that takes two cities and returns a boolean value

    std::vector<std::size_t> gaps = {32767, 16383, 8191, 4095, 2047, 1023, 511, 255, 127, 63, 31, 15, 7, 3, 1};

    if(argument == "population")
    {
      std::vector<City> sortedCities = Citys;
      Timer timer;
      timer.Start();
      shellSort.shellSort(sortedCities, gaps, sortByPopulation);
      timer.Stop();
      for(int i = 0; i < sortedCities.size(); i++)
      {
        cout << i << ". " << sortedCities[i].getCityName() << " " << sortedCities[i].getCountry() << " " << sortedCities[i].getPopulation() << " " << sortedCities[i].getLatitude() << endl;
      }
      cout << "Elapsed time: " << timer.ElapsedMs() << " ms" << endl;
    }
    if(argument == "city")
    {
      std::vector<City> sortedCities = Citys;
      Timer timer;
      timer.Start();
      shellSort.shellSort(sortedCities, gaps, sortByName);
      timer.Stop();
      for(int i = 0; i < sortedCities.size(); i++)
      {
        cout << i << ". " << sortedCities[i].getCityName() << " " << sortedCities[i].getCountry() << " " << sortedCities[i].getPopulation() << " " << sortedCities[i].getLatitude() << endl;
      }
      cout << "Elapsed time: " << timer.ElapsedMs() << " ms" << endl;
    }
    if(argument == "latitude")
    {
      std::vector<City> sortedCities = Citys;
      Timer timer;
      timer.Start();
      shellSort.shellSort(sortedCities, gaps, sortByLat);
      timer.Stop();
      for(int i = 0; i < sortedCities.size(); i++)
      {
        cout << i << ". " << sortedCities[i].getCityName() << " " << sortedCities[i].getCountry() << " " << sortedCities[i].getPopulation() << " " << sortedCities[i].getLatitude() << endl;
      }
      cout << "Elapsed time: " << timer.ElapsedMs() << " ms" << endl;
  } else {
    std::cout << "Unknown command: " << command
              << ". Type :help for the list of commands.\n";
  }
  }
}

// Splits a line into its first word (command) and the rest (argument),
// with surrounding spaces removed from the argument.
void SplitLine(const std::string& line, std::string& command, std::string& argument) 
{
  std::istringstream stream(line);
  stream >> command;
  std::getline(stream, argument);
  const std::size_t first = argument.find_first_not_of(" \t");
  const std::size_t last = argument.find_last_not_of(" \t\r");
  argument = (first == std::string::npos)
  ? ""
    : argument.substr(first, last - first + 1);
}



int main() {
  std::vector<City> Cities;
  Bootstrap(Cities);
  std::string line;
  while (true) {
    std::cout << "> " << std::flush;
    if (!std::getline(std::cin, line)) break;  // End of input.

    std::string command;
    std::string argument;
    SplitLine(line, command, argument);
    if (command.empty()) continue;
    if (command == ":quit") break;
    EvalCommand(command, argument, Cities);
  }
  return 0;
}
