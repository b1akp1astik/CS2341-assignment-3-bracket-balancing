// comment for intital commit of git repository clone
#include <iostream>
#include <algorithm>
#include <chrono>

#include "bracket_checker.h"

using namespace std;

// file names to check are passed on as command line arguments
int main(int argc, char **argv)
{
    bracket_checker check;

    if (argc < 2)
    {
        return 1;
    }
    for (int i = 1; i < argc; ++i)
    {
        check.check_with_callStack(argv[i]);
    }

    // A return code != 0 tells the operating system that there is an issue.
    return 0;
}

// in the terminal type `cd build` and then `./check_brackets test_data/*`