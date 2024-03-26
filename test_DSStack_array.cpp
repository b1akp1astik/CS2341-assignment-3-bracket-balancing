//valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "DSStack_array.h"

// add includes


TEST_CASE("Check that DSStack_array works", "[DSStack_array]")
{
    // add test cases (create lists and specify what the expected output is)

    DSStack_array<std::string> myStringStack;
    DSStack_array<int> myIntStack;

    REQUIRE(myStringStack.empty());
    REQUIRE(myIntStack.empty());
    REQUIRE_FALSE(myStringStack.full());
    REQUIRE_FALSE(myIntStack.full());
    REQUIRE(myStringStack.size() == 0);
    REQUIRE(myIntStack.size() == 0);
    myStringStack.push("goodbye");
    myStringStack.push("world");
    myStringStack.push("hello");
    myIntStack.push(1);
    myIntStack.push(2);
    myIntStack.push(3);
    REQUIRE(myStringStack.top() == "hello");
    REQUIRE(myIntStack.top() == 3);
    REQUIRE(myStringStack.pop() == "hello");
    REQUIRE(myIntStack.pop() == 3);
    REQUIRE_FALSE(myIntStack.empty());
    REQUIRE_FALSE(myIntStack.empty());
    REQUIRE(myStringStack.find("world") == 1);
    REQUIRE(myIntStack.find(2) == 1);
    REQUIRE(myStringStack.find("wrong") == -1);
    REQUIRE(myIntStack.find(23) == -1);
    myIntStack.clear();
    myStringStack.clear();
    REQUIRE(myIntStack.empty());
    REQUIRE(myStringStack.empty());


    // REQUIRE(0 + 1 == 1);
    // This creates an error
}

// you can run the test using Run CTest in the task bar or by running the tests executable. 