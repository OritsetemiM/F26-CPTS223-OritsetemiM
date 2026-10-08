#include "test.hpp"
#include <chrono>
#include <map>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <random>
using namespace std::chrono;

int main()
{

   //debug stuff
   avl_map<int,string> debugMap1;
   debugMap1.insert(10, "Ten");
   debugMap1.insert(20, "Twenty");
   debugMap1.insert(30, "Thirty");

   debugMap1.find(30);
   // TestCases tests;
   // avl_map<int,Uscity> avl;
   // map<int,Uscity> std;
   // std::list<int> ziplist;
   

   // tests.testCopyAssignment();
   // tests.testCopyConstructor();
   // tests.testErase();
   // tests.testFind();
   // tests.testInsert();
   // tests.testMoveAssignment();
   // tests.testMoveConstructor();

   // std::ifstream file("uszips.csv");
   // if(!file.is_open())
   // {
   //    cout << "File didn't open!" << endl;
   // }
   // string line;
   // getline(file,line);


   // Key keys;
   // while(keys.parseLine(file))
   // {
   //    avl.insert(keys.getZipcode(), keys.getValue());
   //    std.insert({keys.getZipcode(), keys.getValue()});
   //    ziplist.push_back(keys.getZipcode());
   // }

   // std::vector<int> selectedZips;

   // //code got from cpp reference
   // std::vector<int> allZips(ziplist.begin(), ziplist.end());
   // std::random_device rd;
   // std::mt19937 gen(rd());
   // std::shuffle(allZips.begin(), allZips.end(), gen);

   // for(int i = 0; i < 1000; i++)
   // {
   //    selectedZips.push_back(allZips[i]);
   // }

   // //avl lookup
   // int found = 0;
   // auto start = steady_clock::now();
   // for (int zip : selectedZips) {
   //    // With your avl_map, compare find(zip) with nullptr instead
   //    if (avl.find(zip) != nullptr) {
   //    ++found;
   //    }
   // }
   // auto stop = steady_clock::now();
   // auto elapsed = duration_cast<nanoseconds>(stop - start);
   // std::cout << "Avl found " << found << " ZIP codes in "
   // << elapsed.count() << " nanoseconds\n";

   // //std::map lookup
   // int foundMap = 0;
   // auto startMap = steady_clock::now();
   // for (int zip : selectedZips) {
   //    // With your avl_map, compare find(zip) with nullptr instead
   //    if (std.find(zip) != std.end()) {
   //    ++foundMap;
   //    }
   // }
   // auto stopMap = steady_clock::now();
   // auto elapsedMap = duration_cast<nanoseconds>(stopMap - startMap);
   // std::cout << "Std::map found " << foundMap << " ZIP codes in "
   // << elapsedMap.count() << " nanoseconds\n";

   // //avl erase
   // found = 0;
   // start = steady_clock::now();
   // for (int zip : selectedZips) {
   //    avl.erase(zip);
   // }
   // stop = steady_clock::now();
   // elapsed = duration_cast<nanoseconds>(stop - start);
   // std::cout << "Avl erased " << selectedZips.size() << " ZIP codes in "
   // << elapsed.count() << " nanoseconds\n";

   // //std::map erase
   // foundMap = 0;
   // startMap = steady_clock::now();
   // for (int zip : selectedZips) {
   //    std.erase(zip);
   // }
   // stopMap = steady_clock::now();
   // elapsedMap = duration_cast<nanoseconds>(stopMap - startMap);
   // std::cout << "Std::map erased " << selectedZips.size() << " ZIP codes in "
   // << elapsedMap.count() << " nanoseconds\n";
   return 0;
}