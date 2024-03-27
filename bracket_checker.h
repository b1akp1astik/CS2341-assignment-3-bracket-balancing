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
    // TODO: improve algorith to check comments and other skippable brackets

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
            if (ch == '(' || ch == '{' || ch == '[')
            {
                stack.push(ch);
                lineStack.push(line);
            }
            else if (ch == ')' || ch == '}' || ch == ']')
            {
                if (stack.empty())
                {
                    // Handle mismatched closing bracket
                    std::cout << "<" << fileName << ">: Unexpected '" << ch << "' at line " << line << "\n";
                    return 1;
                }
                char top = stack.pop();
                size_t topLine = lineStack.pop();
                if ((ch == ')' && top != '(') || (ch == '}' && top != '{') || (ch == ']' && top != '['))
                {
                    // Handle mismatched closing bracket
                    std::cout << "<" << fileName << ">: Bracket mismatch detected for '" << top << "' in line number " << topLine << "\n";
                    return 1;
                }
            }
            else if (ch == '\n')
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
        DSStack_array<char> stack;
        DSStack_array<size_t> lineStack;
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
            if (ch == '(' || ch == '{' || ch == '[')
            {
                stack.push(ch);
                lineStack.push(line);
            }
            else if (ch == ')' || ch == '}' || ch == ']')
            {
                if (stack.empty())
                {
                    // Handle mismatched closing bracket
                    std::cout << "<" << fileName << ">: Unexpected '" << ch << "' at line " << line << "\n";
                    return 1;
                }
                char top = stack.pop();
                size_t topLine = lineStack.pop();
                if ((ch == ')' && top != '(') || (ch == '}' && top != '{') || (ch == ']' && top != '['))
                {
                    // Handle mismatched closing bracket
                    std::cout << "<" << fileName << ">: Bracket mismatch detected for '" << top << "' in line number " << topLine << "\n";
                    return 1;
                }
            }
            else if (ch == '\n')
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
};

#endif