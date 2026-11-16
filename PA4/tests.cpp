#include <cassert>
#include <iostream>
#include <thread>
#include <vector>

#include "timer.h"
#include "city.hpp"
#include "shellSort.hpp"
#include "quickSort.hpp"


//comparators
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

bool sortByNum(const int& a, const int& b)
{
  return a > b;
}

bool sortByStr(const string& a, const string& b)
{
  return a > b;
}


// Timer: after sleeping for 20 ms between Start() and Stop(), the elapsed
// time must be at least 20 ms. Checks that ElapsedMs() reports milliseconds
// and measures the time between the two calls.
void TestTimerMeasuresSleep() {
  Timer timer;
  timer.Start();
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  timer.Stop();
  assert(timer.ElapsedMs() >= 20.0);
}

// Timer (edge case): Stop() right after Start() must never give a negative
// time.
void TestTimerNoWorkIsNotNegative() {
  Timer timer;
  timer.Start();
  timer.Stop();
  assert(timer.ElapsedMs() >= 0.0);
}

void testCorrectness()
{
  std::vector<City> cities(5);
  cities[0].setCityName("New York");
  cities[0].setCityPopulation(1000);
  cities[0].setCountry("America");
  cities[0].setLatitude(50.1);
  cities[1].setCityName("Seattle");
  cities[1].setCityPopulation(100);
  cities[1].setCountry("Mexico");
  cities[1].setLatitude(60.1);
  cities[2].setCityName("Pullman");
  cities[2].setCityPopulation(3000);
  cities[2].setCountry("Canada");
  cities[2].setLatitude(90.1);
  cities[3].setCityName("San Jose");
  cities[3].setCityPopulation(2600);
  cities[3].setCountry("England");
  cities[3].setLatitude(20.1);
  cities[4].setCityName("Santa Cruz");
  cities[4].setCityPopulation(1500);
  cities[4].setCountry("Belgium");
  cities[4].setLatitude(70.1);

  QuickSort<City, bool(*)(const City&, const City&)> quickSort;
  // Test population
  std::vector<City> quickCities = cities;
  quickSort.quickSort(quickCities, 0, quickCities.size() - 1, sortByPopulation);

  assert(quickCities[0].getCityName() == "Pullman");
  assert(quickCities[1].getCityName() == "San Jose");
  assert(quickCities[2].getCityName() == "Santa Cruz");
  assert(quickCities[3].getCityName() == "New York");
  assert(quickCities[4].getCityName() == "Seattle");

  // Test city name
  quickCities = cities;
  quickSort.quickSort(quickCities, 0, quickCities.size() - 1, sortByName);

  assert(quickCities[0].getCityName() == "Seattle");
  assert(quickCities[1].getCityName() == "Santa Cruz");
  assert(quickCities[2].getCityName() == "San Jose");
  assert(quickCities[3].getCityName() == "Pullman");
  assert(quickCities[4].getCityName() == "New York");

  // Test latitude
  quickCities = cities;
  quickSort.quickSort(quickCities, 0, quickCities.size() - 1, sortByLat);

  assert(quickCities[0].getCityName() == "Pullman");
  assert(quickCities[1].getCityName() == "Santa Cruz");
  assert(quickCities[2].getCityName() == "Seattle");
  assert(quickCities[3].getCityName() == "New York");
  assert(quickCities[4].getCityName() == "San Jose");

  ShellSort<City, bool(*)(const City&, const City&)> shellSort;

  std::vector<std::size_t> gaps = {3, 1};

  // Test population
  std::vector<City> shellCities = cities;
  shellSort.shellSort(shellCities, gaps, sortByPopulation);

  assert(shellCities[0].getCityName() == "Pullman");
  assert(shellCities[1].getCityName() == "San Jose");
  assert(shellCities[2].getCityName() == "Santa Cruz");
  assert(shellCities[3].getCityName() == "New York");
  assert(shellCities[4].getCityName() == "Seattle");

  // Test city name
  shellCities = cities;
  shellSort.shellSort(shellCities, gaps, sortByName);

  assert(shellCities[0].getCityName() == "Seattle");
  assert(shellCities[1].getCityName() == "Santa Cruz");
  assert(shellCities[2].getCityName() == "San Jose");
  assert(shellCities[3].getCityName() == "Pullman");
  assert(shellCities[4].getCityName() == "New York");

  // Test latitude
  shellCities = cities;
  shellSort.shellSort(shellCities, gaps, sortByLat);

  assert(shellCities[0].getCityName() == "Pullman");
  assert(shellCities[1].getCityName() == "Santa Cruz");
  assert(shellCities[2].getCityName() == "Seattle");
  assert(shellCities[3].getCityName() == "New York");
  assert(shellCities[4].getCityName() == "San Jose");
}

void testEdgeCases()
{
  //empty
  std::vector<City> emptyCities;
  QuickSort<City, bool(*)(const City&, const City&)> quickSort;
  ShellSort<City, bool(*)(const City&, const City&)> shellSort;
  std::vector<std::size_t> gaps = {3, 1};
  quickSort.quickSort(emptyCities, 0, - 1, sortByPopulation);
  shellSort.shellSort(emptyCities, gaps, sortByPopulation);

  assert(emptyCities.empty());


  //one element
  std::vector<std::size_t> gaps2 = {3, 1};
  std::vector<City> oneCity(1);
  oneCity[0].setCityName("New York");
  oneCity[0].setCityPopulation(1000);
  oneCity[0].setCountry("America");
  oneCity[0].setLatitude(50.1);

  
  quickSort.quickSort(oneCity, 0, oneCity.size() - 1, sortByPopulation);
  assert(oneCity.size() == 1);
  assert(oneCity[0].getCityName() == "New York");

  oneCity[0].setCityName("New York");
  oneCity[0].setCityPopulation(1000);
  oneCity[0].setCountry("America");
  oneCity[0].setLatitude(50.1);


  shellSort.shellSort(oneCity, gaps2, sortByPopulation);
  assert(oneCity.size() == 1);
  assert(oneCity[0].getCityName() == "New York");

  //already sorted
  std::vector<City> cities(5);
  cities[0].setCityName("Pullman");
  cities[0].setCityPopulation(3000);
  cities[0].setCountry("Canada");
  cities[0].setLatitude(90.1);
  cities[1].setCityName("San Jose");
  cities[1].setCityPopulation(2600);
  cities[1].setCountry("England");
  cities[1].setLatitude(20.1);
  cities[2].setCityName("Santa Cruz");
  cities[2].setCityPopulation(1500);
  cities[2].setCountry("Belgium");
  cities[2].setLatitude(70.1);
  cities[3].setCityName("New York");
  cities[3].setCityPopulation(1000);
  cities[3].setCountry("America");
  cities[3].setLatitude(50.1);
  cities[4].setCityName("Seattle");
  cities[4].setCityPopulation(100);
  cities[4].setCountry("Mexico");
  cities[4].setLatitude(60.1);

  quickSort.quickSort(cities, 0, cities.size() - 1, sortByPopulation);

  assert(cities[0].getCityName() == "Pullman");
  assert(cities[1].getCityName() == "San Jose");
  assert(cities[2].getCityName() == "Santa Cruz");
  assert(cities[3].getCityName() == "New York");
  assert(cities[4].getCityName() == "Seattle");


  cities[0].setCityName("Pullman");
  cities[0].setCityPopulation(3000);
  cities[0].setCountry("Canada");
  cities[0].setLatitude(90.1);
  cities[1].setCityName("San Jose");
  cities[1].setCityPopulation(2600);
  cities[1].setCountry("England");
  cities[1].setLatitude(20.1);
  cities[2].setCityName("Santa Cruz");
  cities[2].setCityPopulation(1500);
  cities[2].setCountry("Belgium");
  cities[2].setLatitude(70.1);
  cities[3].setCityName("New York");
  cities[3].setCityPopulation(1000);
  cities[3].setCountry("America");
  cities[3].setLatitude(50.1);
  cities[4].setCityName("Seattle");
  cities[4].setCityPopulation(100);
  cities[4].setCountry("Mexico");
  cities[4].setLatitude(60.1);

  shellSort.shellSort(cities,gaps2,sortByPopulation);

  assert(cities[0].getCityName() == "Pullman");
  assert(cities[1].getCityName() == "San Jose");
  assert(cities[2].getCityName() == "Santa Cruz");
  assert(cities[3].getCityName() == "New York");
  assert(cities[4].getCityName() == "Seattle");


  //reverse order
  cities[4].setCityName("Pullman");
  cities[4].setCityPopulation(3000);
  cities[4].setCountry("Canada");
  cities[4].setLatitude(90.1);
  cities[3].setCityName("San Jose");
  cities[3].setCityPopulation(2600);
  cities[3].setCountry("England");
  cities[3].setLatitude(20.1);
  cities[2].setCityName("Santa Cruz");
  cities[2].setCityPopulation(1500);
  cities[2].setCountry("Belgium");
  cities[2].setLatitude(70.1);
  cities[1].setCityName("New York");
  cities[1].setCityPopulation(1000);
  cities[1].setCountry("America");
  cities[1].setLatitude(50.1);
  cities[0].setCityName("Seattle");
  cities[0].setCityPopulation(100);
  cities[0].setCountry("Mexico");
  cities[0].setLatitude(60.1);

  quickSort.quickSort(cities, 0, cities.size() - 1, sortByPopulation);

  assert(cities[0].getCityName() == "Pullman");
  assert(cities[1].getCityName() == "San Jose");
  assert(cities[2].getCityName() == "Santa Cruz");
  assert(cities[3].getCityName() == "New York");
  assert(cities[4].getCityName() == "Seattle");

  cities[4].setCityName("Pullman");
  cities[4].setCityPopulation(3000);
  cities[4].setCountry("Canada");
  cities[4].setLatitude(90.1);
  cities[3].setCityName("San Jose");
  cities[3].setCityPopulation(2600);
  cities[3].setCountry("England");
  cities[3].setLatitude(20.1);
  cities[2].setCityName("Santa Cruz");
  cities[2].setCityPopulation(1500);
  cities[2].setCountry("Belgium");
  cities[2].setLatitude(70.1);
  cities[1].setCityName("New York");
  cities[1].setCityPopulation(1000);
  cities[1].setCountry("America");
  cities[1].setLatitude(50.1);
  cities[0].setCityName("Seattle");
  cities[0].setCityPopulation(100);
  cities[0].setCountry("Mexico");
  cities[0].setLatitude(60.1);

  shellSort.shellSort(cities,gaps2,sortByPopulation);

  assert(cities[0].getCityName() == "Pullman");
  assert(cities[1].getCityName() == "San Jose");
  assert(cities[2].getCityName() == "Santa Cruz");
  assert(cities[3].getCityName() == "New York");
  assert(cities[4].getCityName() == "Seattle");

  //elements are the same
  std::vector<City> cities2(3);
  cities2[0].setCityName("Pullman");
  cities2[0].setCityPopulation(3000);
  cities2[0].setCountry("Canada");
  cities2[0].setLatitude(90.1);
  cities2[1].setCityName("Pullman");
  cities2[1].setCityPopulation(3000);
  cities2[1].setCountry("Canada");
  cities2[1].setLatitude(90.1);
  cities2[2].setCityName("Pullman");
  cities2[2].setCityPopulation(3000);
  cities2[2].setCountry("Canada");
  cities2[2].setLatitude(90.1);

  quickSort.quickSort(cities2, 0, cities2.size() - 1, sortByPopulation);

  for (int i = 0; i < 3; i++)
  {
      assert(cities2[i].getPopulation() == 3000);
  }

  cities2[0].setCityName("Pullman");
  cities2[0].setCityPopulation(3000);
  cities2[0].setCountry("Canada");
  cities2[0].setLatitude(90.1);
  cities2[1].setCityName("Pullman");
  cities2[1].setCityPopulation(3000);
  cities2[1].setCountry("Canada");
  cities2[1].setLatitude(90.1);
  cities2[2].setCityName("Pullman");
  cities2[2].setCityPopulation(3000);
  cities2[2].setCountry("Canada");
  cities2[2].setLatitude(90.1);

  shellSort.shellSort(cities2,gaps2,sortByPopulation);

  for (int i = 0; i < 3; i++)
  {
      assert(cities2[i].getPopulation() == 3000);
  }

}

void testingGenerality()
{
  std::vector<int> nums = {3,6,2,8};
  std::vector<string> str = {"hi", "yo", "wsp", "dawg"};
  QuickSort<int, bool(*)(const int&, const int&)> quickSortNum;
  ShellSort<int, bool(*)(const int&, const int&)> shellSortNum;
  QuickSort<string, bool(*)(const string&, const string&)> quickSortStr;
  ShellSort<string, bool(*)(const string&, const string&)> shellSortStr;

  std::vector<std::size_t> gaps = {3, 1};

  shellSortNum.shellSort(nums,gaps,sortByNum);
  shellSortStr.shellSort(str, gaps, sortByStr);

  assert(nums[0] == 8);
  assert(nums[1] == 6);
  assert(nums[2] == 3);
  assert(nums[3] == 2);

  assert(str[0] == "yo");
  assert(str[1] == "wsp");
  assert(str[2] == "hi");
  assert(str[3] == "dawg");


  nums = {3,6,2,8};
  str = {"hi", "yo", "wsp", "dawg"};

  quickSortNum.quickSort(nums, 0, nums.size() - 1, sortByNum);
  quickSortStr.quickSort(str, 0, str.size() - 1, sortByStr);

  assert(nums[0] == 8);
  assert(nums[1] == 6);
  assert(nums[2] == 3);
  assert(nums[3] == 2);

  assert(str[0] == "yo");
  assert(str[1] == "wsp");
  assert(str[2] == "hi");
  assert(str[3] == "dawg");

  


}

int main() {
  TestTimerMeasuresSleep();
  TestTimerNoWorkIsNotNegative();
  testCorrectness();
  testEdgeCases();
  testingGenerality();
  std::cout << "All tests passed.\n";
  return 0;
}
