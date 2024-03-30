// comment for intital commit of git repository clone
#include <iostream>
#include <algorithm>
#include <chrono>

#include "bracket_checker.h"
#include <filesystem>

using namespace std;

// file names to check are passed on as command line arguments
int main(int argc, char **argv)
{

    if (argc < 2)
    {
        return 1;
    }

    bracket_checker check;
    std::filesystem::path directory(argv[1]);
    auto start = std::chrono::high_resolution_clock::now();
    // iterate through entire directory recursively to check each files brackets
    for (const auto &entry : std::filesystem::recursive_directory_iterator(directory))
    {
        // check if entry.path() is a file
        if (std::filesystem::is_regular_file(entry.path()))
        {
            check.check_with_array(entry.path());
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time = end - start;
    std::cout << "Checking all files with array stack took " << time.count() * 1000 << " milliseconds" << endl;

    auto start2 = std::chrono::high_resolution_clock::now();
    // iterate through entire directory recursively to check each files brackets
    for (const auto &entry : std::filesystem::recursive_directory_iterator(directory))
    {
        // check if entry.path() is a file
        if (std::filesystem::is_regular_file(entry.path()))
        {
            check.check_with_list(entry.path());
        }
    }
    auto end2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time2 = end2 - start2;
    std::cout << "Checking all files with list stack took " << time2.count() * 1000 << " milliseconds\n" << endl;
    if(time2 > time){
    std::chrono::duration<double> time3 = time2 - time;
    std::cout << "The array stack was faster\n";
    std::cout << "Timing difference between data structures is " << time3.count() * 1000 << " milliseconds" << endl;
    }
    else{
    std::chrono::duration<double> time3 = time - time2;
    std::cout << "The list stack was faster\n";
    std::cout << "Timing difference between data structures is " << time3.count() * 1000 << " milliseconds" << endl;
    }
    std::cout << "Array: " << time.count()*1000 << " ms\n" << "List: " << time2.count()*1000 << " ms\n";
    return 0;
}

// in the terminal type `cd build` and then `./check_brackets test_data/*`