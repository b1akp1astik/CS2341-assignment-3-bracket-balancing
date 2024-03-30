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
    /// @brief default constructor
    bracket_checker() {}

    /// @brief uses a list stack data structure to check for balanced brackets O(n)
    /// @param fileName string of file to be checked
    /// @return 0 if no errors, else 1
    int check_with_list(std::string fileName)
    {
        DSStack_list<std::string> stack;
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
            // using string to hold "/*" in stack
            std::string s(1, ch);
            // check for comments
            if (ch == '/')
            {
                in.get(ch);
                if (ch == '/')
                {
                    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    line++;
                    continue;
                }
                else if (ch == '*')
                {
                    stack.push(s + ch);
                    lineStack.push(line);
                    char prev = ch;
                    while (in.get(ch))
                    {
                        if (ch == '/' && prev == '*')
                        {
                            stack.pop();
                            lineStack.pop();
                            break;
                        }
                        if (ch == '\n')
                        {
                            line++;
                        }
                        prev = ch;
                    }
                }
            }

            else if (ch == '(' || ch == '{' || ch == '[' || ch == '"' || ch == '\'')
            {
                stack.push(s);
                lineStack.push(line);
                // check for strings and chars
                if (ch == '"' || ch == '\'')
                {
                    char prev = ch;
                    while (in.get(ch))
                    {
                        if (ch == stack.top()[0] && prev != '\\')
                        {
                            stack.pop();
                            lineStack.pop();
                            break;
                        }
                        if (ch == '\n')
                        {
                            line++;
                        }
                        prev = ch;
                    }
                }
            }
            else if (ch == ')' || ch == '}' || ch == ']')
            {
                if (stack.empty())
                {
                    // Handle mismatched closing bracket
                    std::cout << "<" << fileName << ">: Unexpected '" << ch << "' at line " << line << "\n";
                    return 1;
                }
                std::string top = stack.pop();
                size_t topLine = lineStack.pop();
                if ((ch == ')' && top != "(") || (ch == '}' && top != "{") || (ch == ']' && top != "["))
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
                      << ">: Unclosed "
                      << stack.pop() << " at line number " << lineStack.pop() << "\n";
            return 1;
        }
    }

    /// @brief uses an array stack data structure to check for balanced brackets O(n)
    /// @param fileName string of file to be checked
    /// @return 0 if no errors, else 1
    int check_with_array(std::string fileName) // todo copy list algorithm here
    {
        DSStack_array<std::string> stack;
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
            // using string to hold "/*" in stack
            std::string s(1, ch);
            // check for comments
            if (ch == '/')
            {
                in.get(ch);
                if (ch == '/')
                {
                    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    line++;
                    continue;
                }
                else if (ch == '*')
                {
                    stack.push(s + ch);
                    lineStack.push(line);
                    char prev = ch;
                    while (in.get(ch))
                    {
                        if (ch == '/' && prev == '*')
                        {
                            stack.pop();
                            lineStack.pop();
                            break;
                        }
                        if (ch == '\n')
                        {
                            line++;
                        }
                        prev = ch;
                    }
                }
            }

            else if (ch == '(' || ch == '{' || ch == '[' || ch == '"' || ch == '\'')
            {
                stack.push(s);
                lineStack.push(line);
                // check for strings
                if (ch == '"' || ch == '\'')
                {
                    char prev = ch;
                    while (in.get(ch))
                    {
                        if (ch == stack.top()[0] && prev != '\\')
                        {
                            stack.pop();
                            lineStack.pop();
                            break;
                        }
                        if (ch == '\n')
                        {
                            line++;
                        }
                        prev = ch;
                    }
                }
            }
            else if (ch == ')' || ch == '}' || ch == ']')
            {
                if (stack.empty())
                {
                    // Handle mismatched closing bracket
                    std::cout << "<" << fileName << ">: Unexpected '" << ch << "' at line " << line << "\n";
                    return 1;
                }
                std::string top = stack.pop();
                size_t topLine = lineStack.pop();
                if ((ch == ')' && top != "(") || (ch == '}' && top != "{") || (ch == ']' && top != "["))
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
                      << ">: Unclosed "
                      << stack.pop() << " at line number " << lineStack.pop() << "\n";
            return 1;
        }
    }

    int check_with_callStack(std::string fileName)
    {
        std::ifstream in;
        in.open(fileName);
        if (!in.is_open())
        {
            throw std::runtime_error("Error reading file");
        }

        char ch;
        size_t line = 1;
        size_t bracketLine;
        std::cout << "Checking "
                  << "<" << fileName << ">\n";
        while (in.get(ch))
        {
            // check for comments
            if (ch == '/')
            {
                in.get(ch);
                if (ch == '/')
                {
                    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    line++;
                    continue;
                }
                else if (ch == '*')
                {
                    char prev = ch;
                    while (in.get(ch))
                    {
                        if (ch == '/' && prev == '*')
                        {
                            break;
                        }
                        if (ch == '\n')
                        {
                            line++;
                        }
                        prev = ch;
                    }
                }
            }
            // check for strings and chars
            if (ch == '"' || ch == '\'')
            {
                char prev = ch;
                while (in.get(ch))
                {
                    if ((ch == '"' || ch == '\'') && prev != '\\')
                    {
                        break;
                    }
                    if (ch == '\n')
                    {
                        line++;
                    }
                    prev = ch;
                }
            }
            if (ch == '\n')
                line++;
            if (ch == '{' || ch == '(' || ch == '[')
            {
                bracketLine = line;
                if (!checker(ch, in, line, bracketLine))
                {
                    return 1;
                }
            }
            else if (ch == '}' || ch == ']' || ch == ')')
            {
                std::cout << "<" << fileName << ">: Unexpected '" << ch << "' at line " << line << "\n";
                return 1;
            }
        }
        std::cout << "<" << fileName << ">: OK\n";
        return 0;
    }

    bool checker(char prev_open, std::ifstream &file, size_t &line, size_t &bracketLine)
    {
        char matching;
        switch (prev_open)
        {
        case '{':
        {
            matching = '}';
            break;
        }
        case '[':
        {
            matching = ']';
            break;
        }
        case '(':
        {
            matching = ')';
            break;
        }
        }
        char ch;
        while (file.get(ch))
        {
            // check for comments
            if (ch == '/')
            {
                file.get(ch);
                if (ch == '/')
                {
                    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    line++;
                    continue;
                }
                else if (ch == '*')
                {
                    char prev = ch;
                    while (file.get(ch))
                    {
                        if (ch == '/' && prev == '*')
                        {
                            break;
                        }
                        if (ch == '\n')
                        {
                            line++;
                        }
                        prev = ch;
                    }
                }
            }
            // check for strings and chars
            if (ch == '"' || ch == '\'')
            {
                char prev = ch;
                while (file.get(ch))
                {
                    if ((ch == '"' || ch == '\'') && prev != '\\')
                    {
                        break;
                    }
                    if (ch == '\n')
                    {
                        line++;
                    }
                    prev = ch;
                }
            }
            if (ch == '\n')
                line++;
            if (ch == '{' || ch == '(' || ch == '[')
            {
                size_t thisBracketLine = line;
                if (!checker(ch, file, line, thisBracketLine))
                {
                    return false;
                }
            }
            else if (ch == '}' || ch == ']' || ch == ')')
            {
                if (ch == matching)
                {
                    return true;
                }
                std::cout << "Bracket mismatch detected for '" << prev_open << "' in line number " << bracketLine << "\n";
                return false;
            }
        }
        std::cout << "Unclosed "
                  << prev_open << " at line number " << bracketLine << "\n";
        return false;
    }
};

#endif