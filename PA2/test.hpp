#include "avlmap.hpp"
#include <cassert>

class TestCases
{
    public:
        void testInsert()
        {
            Key zipcodes;
            avl_map<int, string> map;
            avl_map<int, string> map2;
            map.insert(10,"Ten");
            map.insert(20,"Twenty");
            map.insert(30,"Thirty");

            //testing insert
            assert(*map.find(10) == "Ten");
            assert(*map.find(20) == "Twenty");
            assert(*map.find(30) == "Thirty");

            //testing duplicate
            map2.insert(10,"Ten");
            map2.insert(10, "New Ten");

            assert(*map2.find(10) == "Ten");
        }

        void testFind()
        {
            Key zipcodes;
            avl_map<int, string> map;
            map.insert(10,"Ten");

            assert(*map.find(10) == "Ten");
            assert(map.find(103) == nullptr);
        }

        void testCopyConstructor()
        {
            avl_map<int, string> map1;
            map1.insert(10, "Ten");
            map1.insert(20, "Twenty");
            avl_map<int, string> map2(map1);
            assert(*map2.find(10) == "Ten");
            assert(*map2.find(20) == "Twenty");

            //test to show its a deep copy

            map2.insert(30, "Thirty");

            assert(map2.find(30) != nullptr);
            assert(map1.find(30) == nullptr);
        }
        void testCopyAssignment()
        {
            avl_map<int, string> map1;
            map1.insert(10, "Ten");
            map1.insert(20, "Twenty");

            avl_map<int, string> map2;
            map2.insert(30, "Thirty");
            map2.insert(40, "Forty");

            map1 = map2;

            assert(*map1.find(30) == "Thirty");
            assert(*map1.find(40) == "Forty");

            assert(map1.find(10) == nullptr);
            assert(map1.find(20) == nullptr);

            //self asignment

            map1 = map1;

            assert(*map1.find(30) == "Thirty");
            assert(*map1.find(40) == "Forty");

        }

        void testMoveConstructor()
        {
            avl_map<int, string> map1;
            map1.insert(10, "Ten");
            map1.insert(20, "Twenty");

            avl_map<int, string> moved(std::move(map1));

            assert(*moved.find(10) == "Ten");
            assert(*moved.find(20) == "Twenty");

            assert(map1.find(10) == nullptr);
        }

        void testMoveAssignment()
        {
            avl_map<int, string> map1;
            avl_map<int, string> moved;

            map1.insert(10,"Ten");
            map1.insert(20,"Twenty");

            moved.insert(30,"Thirty");
            moved.insert(40,"Forty");

            moved = std::move(map1);

            assert(*moved.find(10) == "Ten");
            assert(*moved.find(20) == "Twenty");

            assert(moved.find(30) == nullptr);
            assert(moved.find(40) == nullptr);

            map1.insert(50, "Fifty");
            assert(*map1.find(50) == "Fifty");

        }

};