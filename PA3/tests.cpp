#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "avlmap.hpp"

using namespace std;

// Normal case: plain fields with no quotes.
// Checks that the line is split at every comma and nothing else.
void TestParseCsvLinePlainFields()
{
    vector<string> f = ParseCsvLine("abc123,Koala Rattle,$7.99");
    assert(f.size() == 3);
    assert(f[0] == "abc123");
    assert(f[1] == "Koala Rattle");
    assert(f[2] == "$7.99");
}

// Edge case: a quoted field that contains commas.
// The commas inside the quotes belong to the field and must not split it.
void TestParseCsvLineQuotedComma()
{
    vector<string> f = ParseCsvLine("id1,\"Clothing, Shoes & Jewelry\",$5.00");
    assert(f.size() == 3);
    assert(f[1] == "Clothing, Shoes & Jewelry");
}

// Edge case: a doubled quote inside a quoted field.
// Product names such as 41" Longboard are stored as "41"" Longboard".
void TestParseCsvLineEscapedQuote()
{
    vector<string> f = ParseCsvLine("id2,\"41\"\" Longboard\"");
    assert(f.size() == 2);
    assert(f[1] == "41\" Longboard");
}

// Edge case: empty fields, including one at the very end of the line.
// Empty values must still count as fields so later columns stay in place.
void TestParseCsvLineEmptyFields()
{
    vector<string> f = ParseCsvLine("id3,,Toys,,");
    assert(f.size() == 5);
    assert(f[1] == "");
    assert(f[2] == "Toys");
    assert(f[3] == "");
    assert(f[4] == "");
}

// Edge case: a line saved with a Windows line ending.
// The trailing '\r' must not end up inside the last field.
void TestParseCsvLineWindowsLineEnding()
{
    vector<string> f = ParseCsvLine("id4,Puzzle\r");
    assert(f.size() == 2);
    assert(f[1] == "Puzzle");
}

//constructor and destructor are indirectly tested her and dont really need an edge case
//due to how straight foward they are

void testRotations()
{
    //RR rotation check to make sure rotation worked and correct root key/value
    avl_map<int, string> map;
    map.insert(10,"Ten");
    map.insert(20,"Twenty");
    map.insert(30,"Thirty");
    assert(map.getRoot()->getKey() == 20);

    //LL rotation check to make sure rotation worked and correct root key/value
    avl_map<int, string> map2;
    map2.insert(10,"Ten");
    map2.insert(5,"Five");
    map2.insert(1,"One");
    assert(map2.getRoot()->getKey() == 5);

    //LR rotation check to make sure rotation worked and correct root key/value
    avl_map<int, string> map3;
    map2.insert(30,"Thirty");
    map2.insert(10,"Ten");
    map2.insert(20,"Twenty");
    assert(map2.getRoot()->getKey() == 20);

    //LR rotation check to make sure rotation worked and correct root key/value
    avl_map<int, string> map4;
    map2.insert(10,"Ten");
    map2.insert(30,"Thirty");
    map2.insert(20,"Twenty");
    assert(map2.getRoot()->getKey() == 20);
    
}
void testInsert()
{
    avl_map<int, string> map;
    avl_map<int, string> map2;
    map.insert(10,"Ten");
    map.insert(20,"Twenty");
    map.insert(30,"Thirty");

    //testing insert with multiple nodes to make sure that all the nodes are
    //in the tree when the command is called
    assert(*map.find(10) == "Ten");
    assert(*map.find(20) == "Twenty");
    assert(*map.find(30) == "Thirty");

    //edge case: testing duplicates to make sure the new node isn't replaced with the
    //same duplicate key
    map2.insert(10,"Ten");
    map2.insert(10, "New Ten");

    assert(*map2.find(10) == "Ten");
}

void testFind()
{
    avl_map<int, string> map;
    map.insert(10,"Ten");

    //testing find on one node to make sure a node can actually be found
    assert(*map.find(10) == "Ten");
    assert(map.find(103) == nullptr);

    avl_map<int,string> map2;
    
    //edge case: testing on a empty tree to see if nullptr is returned
    //and not garbage values or something random
    assert(map2.find(10) == nullptr);
}

void testCopyConstructor()
{
    avl_map<int, string> map1;
    map1.insert(10, "Ten");
    map1.insert(20, "Twenty");
    avl_map<int, string> map2(map1);

    //test to see if map1 is copied into map2 correctly 
    assert(*map2.find(10) == "Ten");
    assert(*map2.find(20) == "Twenty");


    //edge case: testing if copy is a deep copy not just another pointer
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

    //testing if = copies map2 into map 1 correctly
    assert(*map1.find(30) == "Thirty");
    assert(*map1.find(40) == "Forty");

    assert(map1.find(10) == nullptr);
    assert(map1.find(20) == nullptr);

    //edge case: checking if copy assignment does self asignment correctly
    //(nothing changes)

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

    //checking if map1's contents are moved into the moved map correctly
    assert(*moved.find(10) == "Ten");
    assert(*moved.find(20) == "Twenty");

    //edge case: checking if the source map is empty yet still usable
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

    //testing if the move worked from map1 to move
    assert(*moved.find(10) == "Ten");
    assert(*moved.find(20) == "Twenty");

    //testing if the moved map's old contents are no longer there due to the move
    assert(moved.find(30) == nullptr);
    assert(moved.find(40) == nullptr);

    //edge case: testing if map1 is still useable after the move
    map1.insert(50, "Fifty");
    assert(*map1.find(50) == "Fifty");
}


int main()
{
    TestParseCsvLinePlainFields();
    TestParseCsvLineQuotedComma();
    TestParseCsvLineEscapedQuote();
    TestParseCsvLineEmptyFields();
    TestParseCsvLineWindowsLineEnding();

    // TODO: add test functions for your container(s) and call them here

    cout << "All tests passed." << endl;
    return 0;
}
