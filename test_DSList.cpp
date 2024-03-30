// valgrind check successful no memory leaks
#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "DSList.h"
#include "DSStack_list.h"

// add includes

TEST_CASE("Check that DSList works", "[DSList]")
{
    DSList<std::string> myStringList;
    DSList<int> myIntList;
    DSList<char> myCharList;

    // add test cases (create lists and specify what the expected output is)

    // tests DSList
    SECTION("testing empty returns true")
    {
        REQUIRE(myStringList.empty());
        REQUIRE(myIntList.empty());
        REQUIRE(myCharList.empty());
    }

    myStringList.push_front("Hello");
    myIntList.push_front(1);
    myCharList.push_front('a');

    SECTION("testing push_front and get_head_data")
    {
        REQUIRE(myStringList.get_head_data() == "Hello");
        REQUIRE(myIntList.get_head_data() == 1);
        REQUIRE(myCharList.get_head_data() == 'a');
    }

    SECTION("Testing copy constructor")
    {
        DSList<std::string> myStringList2(myStringList);
        DSList<int> myIntList2(myIntList);
        DSList<char> myCharList2(myCharList);
        REQUIRE(myStringList2.get_head_data() == "Hello");
        REQUIRE(myIntList2.get_head_data() == 1);
        REQUIRE(myCharList2.get_head_data() == 'a');
    }

    SECTION("Testing = assignment operator")
    {
        DSList<std::string> myStringList3 = myStringList;
        DSList<int> myIntList3 = myIntList;
        DSList<char> myCharList3 = myCharList;
        REQUIRE(myStringList3.get_head_data() == "Hello");
        REQUIRE(myIntList3.get_head_data() == 1);
        REQUIRE(myCharList3.get_head_data() == 'a');
    }

    SECTION("Testing push back and size")
    {
        REQUIRE(myStringList.size() == 1);
        REQUIRE(myCharList.size() == 1);
        REQUIRE(myIntList.size() == 1);
        myStringList.push_back("World");
        myCharList.push_back('b');
        myCharList.push_back('c');
        REQUIRE(myStringList.size() == 2);
        REQUIRE(myCharList.size() == 3);
        REQUIRE(myIntList.size() == 1);
    }

    SECTION("Testing clear and empty")
    {
        REQUIRE_FALSE(myStringList.empty());
        REQUIRE_FALSE(myIntList.empty());
        REQUIRE_FALSE(myCharList.empty());
        myStringList.clear();
        myIntList.clear();
        myCharList.clear();
        REQUIRE(myStringList.empty());
        REQUIRE(myIntList.empty());
        REQUIRE(myCharList.empty());
    }

    SECTION("Testing find and push_back")
    {
        myStringList.push_back("World");
        myCharList.push_back('b');
        myCharList.push_back('c');
        for (size_t i = 2; i < 5; i++)
        {
            myIntList.push_back(i);
        }
        REQUIRE(myStringList.find("World") == 1);
        REQUIRE(myStringList.find("Hello") == 0);
        REQUIRE(myCharList.find('c') == 2);
        REQUIRE(myIntList.find(4) == 3);
        REQUIRE(myIntList.find(99) == -1);
    }

    myStringList.clear();
    myIntList.clear();
    myCharList.clear();
    SECTION("Testing pop_front")
    {
        myCharList.push_back('9');
        myStringList.push_back("9");
        myIntList.push_back(9);
        myCharList.push_back('y');
        myStringList.push_back("abc");
        myIntList.push_back(5);
        REQUIRE(myCharList.pop_front() == '9');
        REQUIRE(myStringList.pop_front() == "9");
        REQUIRE(myIntList.pop_front() == 9);
        REQUIRE(myCharList.pop_front() == 'y');
        REQUIRE(myStringList.pop_front() == "abc");
        REQUIRE(myIntList.pop_front() == 5);
    }

    SECTION("Testing pop_back")
    {
        myCharList.push_front('9');
        myStringList.push_front("9");
        myIntList.push_front(9);
        myCharList.push_front('y');
        myStringList.push_front("abc");
        myIntList.push_front(5);
        REQUIRE(myCharList.pop_back() == '9');
        REQUIRE(myStringList.pop_back() == "9");
        REQUIRE(myIntList.pop_back() == 9);
        REQUIRE(myCharList.pop_back() == 'y');
        REQUIRE(myStringList.pop_back() == "abc");
        REQUIRE(myIntList.pop_back() == 5);
    }

    // tests DSStack_list
    DSStack_list<int> stack;

    SECTION("tesing empty and push")
    {
        REQUIRE(stack.empty());
        stack.push(1);
        stack.push(3);
        stack.push(6);
        stack.push(8);
        stack.push(2);
        REQUIRE_FALSE(stack.empty());
    }

    SECTION("testing top and size")
    {
        stack.push(1);
        stack.push(3);
        stack.push(6);
        stack.push(8);
        stack.push(2);
        REQUIRE(stack.top() == 2);
        REQUIRE(stack.size() == 5);
    }

    SECTION("testing pop")
    {
        stack.push(1);
        stack.push(3);
        stack.push(6);
        stack.push(8);
        stack.push(2);
        REQUIRE(stack.pop() == 2);
        REQUIRE(stack.pop() == 8);
        REQUIRE(stack.pop() == 6);
        REQUIRE_FALSE(stack.pop() == 1);
        REQUIRE_FALSE(stack.top() == 3);
    }

    SECTION("testing clear and empty")
    {
        stack.push(1);
        stack.push(3);
        stack.push(6);
        stack.push(8);
        stack.push(2);
        stack.clear();
        REQUIRE(stack.empty());
    }
}

// you can run the test using Run CTest in the task bar or by running the tests executable.