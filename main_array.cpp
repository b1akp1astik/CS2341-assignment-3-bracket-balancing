// comment for intital commit of git repository clone
// tested successfully
#include <iostream>
#include <algorithm>
#include <chrono>

#include "DSList.h"
#include "DSStack_array.h"
#include "bracket_checker.h"

using namespace std;

// file names to check are passed on as command line arguments
int main(int argc, char **argv)
{
    bracket_checker check;
    int returnValue = 0;
    int checkValue;
    std::chrono::high_resolution_clock::time_point time1, time2;
    std::chrono::duration<double> time;
    auto start = std::chrono::high_resolution_clock::now();

    if (argc < 2)
    {
        auto end = std::chrono::high_resolution_clock::now();
        time = end - start;
        std::cout << "Nothing to check (this took " << time.count() * 1000 << " milliseconds)\n";
        return 1;
    }

    for (int i = 1; i < argc; ++i)
    {
        time1 = std::chrono::high_resolution_clock::now();
        if (check.check_with_array(argv[i]) == 1)
        {
            returnValue = 1;
            checkValue = 1;
        }
        else
        {
            checkValue = 0;
        }
        time2 = std::chrono::high_resolution_clock::now();
        time = time2 - time1;
        if (checkValue == 0)
        {
            std::cout << argv[i] << "Check successful (this took " << time.count() * 1000 << " milliseconds)\n";
        }
        else
        {
            std::cout << argv[i] << "Check failed (this took " << time.count() * 1000 << " milliseconds)\n";
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    time = end - start;
    std::cout << "Checking all files took " << time.count() * 1000 << " milliseconds" << endl;

    // A return code != 0 tells the operating system that there is an issue.
    return returnValue;
}

// in the terminal type `cd build` and then `./check_brackets test_data/*`