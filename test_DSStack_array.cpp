// valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "DSStack_array.h"

// add includes

TEST_CASE("Check that DSStack_array works", "[DSStack_array]")
{
    // add test cases (create lists and specify what the expected output is)
    // remove stack.find tests. only test DSLIST functions

    DSStack_array<std::string> myStringStack;
    DSStack_array<int> myIntStack;

    // add sections for each major function. Have around 3 tests per function
    SECTION("testing empty returns true")
    {
        REQUIRE(myIntStack.empty());
        REQUIRE(myStringStack.empty());
    }

    SECTION("testing push")
    {
        myStringStack.push("goodbye");
        REQUIRE(myStringStack.top() == "goodbye");
        myStringStack.push("world");
        REQUIRE(myStringStack.top() == "world");
        myStringStack.push("hello");
        REQUIRE(myStringStack.top() == "hello");
        myIntStack.push(1);
        REQUIRE(myIntStack.top() == 1);
        myIntStack.push(2);
        REQUIRE(myIntStack.top() == 2);
        myIntStack.push(3);
        REQUIRE(myIntStack.top() == 3);
    }

    SECTION("testing empty returns false")
    {
        myIntStack.push(1);
        myStringStack.push("hello");
        REQUIRE_FALSE(myIntStack.empty());
        REQUIRE_FALSE(myStringStack.empty());
    }

    SECTION("testing full")
    {
        REQUIRE_FALSE(myIntStack.full());
        REQUIRE_FALSE(myStringStack.full());
        while (!myIntStack.full() && !myStringStack.full())
        {
            myIntStack.push(1);
            myStringStack.push("hello");
        }
        REQUIRE(myIntStack.full());
        REQUIRE(myStringStack.full());
    }

    SECTION("testing size")
    {
        REQUIRE(myIntStack.size() == 0);
        REQUIRE(myStringStack.size() == 0);
        for (int i = 1; i <= 3; i++)
        {
            myIntStack.push(i);
            myStringStack.push("yes");
            REQUIRE(myIntStack.size() == i);
            REQUIRE(myStringStack.size() == i);
        }
    }

    SECTION("testing top")
    {
        myIntStack.push(1);
        myStringStack.push("Yes");
        REQUIRE(myIntStack.top() == 1);
        REQUIRE(myStringStack.top() == "Yes");
        myIntStack.push(2);
        myStringStack.push("No");
        REQUIRE(myIntStack.top() == 2);
        REQUIRE(myStringStack.top() == "No");
        myIntStack.push(3);
        myStringStack.push("Maybe");
        REQUIRE(myIntStack.top() == 3);
        REQUIRE(myStringStack.top() == "Maybe");
    }

    SECTION("testing pop")
    {
        myIntStack.push(1);
        myStringStack.push("Yes");
        myIntStack.push(2);
        myStringStack.push("No");
        myIntStack.push(3);
        myStringStack.push("Maybe");
        REQUIRE(myIntStack.pop() == 3);
        REQUIRE(myStringStack.pop() == "Maybe");
        REQUIRE(myIntStack.pop() == 2);
        REQUIRE(myStringStack.pop() == "No");
        REQUIRE(myIntStack.pop() == 1);
        REQUIRE(myStringStack.pop() == "Yes");
    }

    SECTION("testing clear")
    {
        myStringStack.push("Trae");
        myIntStack.push(31);
        REQUIRE(myStringStack.top() == "Trae");
        REQUIRE(myIntStack.top() == 31);
        myStringStack.clear();
        myIntStack.clear();
        REQUIRE(myStringStack.size() == 0);
        REQUIRE(myIntStack.size() == 0);
    }
}

// you can run the test using Run CTest in the task bar or by running the tests executable.