#ifndef bracket_checker_H
#define bracket_checker_H

#include <iostream>
#include <fstream>
#include "DSStack_array.h"
#include "DSStack_list.h"

class bracket_checker
{
private:
public:
    bracket_checker() {}

    int check_with_list(std::string fileName)
    {
        DSStack_list<char> stack;
        DSStack_list<size_t> lineStack;
        std::ifstream in;
        in.open(fileName);
        if (!in.is_open())
        {
            throw std::runtime_error("Error reading file");
        }

        char ch;
        size_t line = 1;
        while (in.get(ch))
        {

            if (ch == '(')
            {
                stack.push(ch);
                lineStack.push(line);
            }
            if (ch == '{')
            {
                stack.push(ch);
                lineStack.push(line);
            }
            if (ch == '[')
            {
                stack.push(ch);
                lineStack.push(line);
            }

            if (ch == ')' && stack.top() == '(')
            {
                stack.pop();
                lineStack.pop();
            }
            if (ch == '}' && stack.top() == '{')
            {
                stack.pop();
                lineStack.pop();
            }
            if (ch == ']' && stack.top() == '[')
            {
                stack.pop();
                lineStack.pop();
            }

            if (ch == '\n')
            {
                line++;
            }
        }

        in.close();

        if (stack.empty())
        {
            std::cout << "<" << fileName << ">: OK\n";
            return 0;
        }
        else
        {
            std::cout << "<" << fileName
                      << ">: Bracket mismatch detected for "
                      << stack.pop() << " in line number " << lineStack.pop() << "\n";
            return 1;
        }
    }

    int check_with_array(std::string fileName)
    {
        
    }
};

#endif