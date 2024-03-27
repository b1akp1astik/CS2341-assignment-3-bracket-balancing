//valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "DSList.h"
#include "DSStack_list.h"

// add includes

TEST_CASE("Check that DSList works", "[DSList]")
{
    DSList<std::string> myStringList;
    DSList<int> myIntList;
    DSList<std::string> myStrings2 = myStringList;

    // add test cases (create lists and specify what the expected output is)

    // tests DSList
    REQUIRE(myStringList.empty());
    REQUIRE(myIntList.empty());
    REQUIRE(myStrings2.empty());
    REQUIRE(myIntList.size() == 0);
    REQUIRE(myIntList.find(8) == -1);
    myStringList.push_back("hello");
    myStringList.push_front("goodbye");
    myIntList.push_front(7);
    REQUIRE_FALSE(myStringList.empty());
    REQUIRE(myStringList.find("hello") == 1);
    REQUIRE(myStringList.pop_front() == "goodbye");
    REQUIRE(myStringList.find("hello") == 0);
    REQUIRE(myStringList.pop_back() == "hello");
    REQUIRE(myStringList.empty());
    REQUIRE_FALSE(myIntList.empty());
    myIntList.clear();
    REQUIRE(myIntList.empty());
    myIntList.push_front(3);
    myIntList.push_front(5);
    myIntList.push_front(1);
    myIntList.push_back(2);
    DSList<int> newList = myIntList;
    REQUIRE(newList.find(5) == 1);
    REQUIRE(newList.find(2) == 3);
    REQUIRE(newList.size() == 4);
    REQUIRE(newList.pop_back() == 2);
    REQUIRE(newList.pop_front() == 1);
    REQUIRE(newList.find(1) == -1);
    REQUIRE(newList.find(5) == 0);
    REQUIRE(newList.find(3) == 1);
    newList.clear();
    REQUIRE(newList.empty());
    
    // tests DSStack_list
    DSStack_list<int> stack;
    stack.push(1);
    stack.push(3);
    stack.push(6);
    stack.push(8);
    stack.push(2);

    REQUIRE_FALSE(stack.empty());
    REQUIRE(stack.top() == 2);
    REQUIRE(stack.size() == 5);
    REQUIRE(stack.pop() == 2);
    REQUIRE(stack.pop() == 8);
    REQUIRE(stack.pop() == 6);
    REQUIRE_FALSE(stack.pop() == 1);
    REQUIRE_FALSE(stack.top() == 3);
    REQUIRE(stack.find(1) == 0);
    stack.clear();
    REQUIRE(stack.empty());





    // REQUIRE(0 + 1 == 1);
    // This creates an error
    // REQUIRE(0 == 1);
}

// you can run the test using Run CTest in the task bar or by running the tests executable. 