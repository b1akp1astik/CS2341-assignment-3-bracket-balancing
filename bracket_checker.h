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
                      << ">: Bracket mismatch detected for "
                      << stack.pop() << " in line number " << lineStack.pop() << "\n";
            return 1;
        }
    }

//TODO: finish this function
    // int check_with_callStack(std::string fileName){
    //     std::ifstream in;
    //     in.open(fileName);
    //     if (!in.is_open())
    //     {
    //         throw std::runtime_error("Error reading file");
    //     }

    //     char ch;
    //     char prev;
    //     size_t line = 1;
    //     bool ignore = false;
    //     while (in.get(ch))
    //     {checker(ch, prev, line, ignore);
    //     prev = ch;}
    // }

    // int checker(char current, char prev, size_t line, bool ignore) // todo copy list algorithm here
    // {
    //         if (ch == '/')
    //         {
    //             in.get(ch);
    //             if (ch == '/')
    //             {
    //                 in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    //                 line++;
    //                 continue;
    //             }
    //             else if (ch == '*')
    //             {
    //                 stack.push(s + ch);
    //                 lineStack.push(line);
    //                 char prev = ch;
    //                 while (in.get(ch))
    //                 {
    //                     if (ch == '/' && prev == '*')
    //                     {
    //                         stack.pop();
    //                         lineStack.pop();
    //                         break;
    //                     }
    //                     if (ch == '\n')
    //                     {
    //                         line++;
    //                     }
    //                     prev = ch;
    //                 }
    //             }
    //         }

    //         else if (ch == '(' || ch == '{' || ch == '[' || ch == '"' || ch == '\'')
    //         {
    //             stack.push(s);
    //             lineStack.push(line);
    //             if (ch == '"' || ch == '\'')
    //             {
    //                 char prev = ch;
    //                 while (in.get(ch))
    //                 {
    //                     if (ch == stack.top()[0] && prev != '\\')
    //                     {
    //                         stack.pop();
    //                         lineStack.pop();
    //                         break;
    //                     }
    //                     if (ch == '\n')
    //                     {
    //                         line++;
    //                     }
    //                     prev = ch;
    //                 }
    //             }
    //         }
    //         else if (ch == ')' || ch == '}' || ch == ']')
    //         {
    //             if (stack.empty())
    //             {
    //                 // Handle mismatched closing bracket
    //                 std::cout << "<" << fileName << ">: Unexpected '" << ch << "' at line " << line << "\n";
    //                 return 1;
    //             }
    //             std::string top = stack.pop();
    //             size_t topLine = lineStack.pop();
    //             if ((ch == ')' && top != "(") || (ch == '}' && top != "{") || (ch == ']' && top != "["))
    //             {
    //                 // Handle mismatched closing bracket
    //                 std::cout << "<" << fileName << ">: Bracket mismatch detected for '" << top << "' in line number " << topLine << "\n";
    //                 return 1;
    //             }
    //         }
    //         else if (ch == '\n')
    //         {
    //             line++;
    //         }
    //     }
    //     in.close();

    //     if (stack.empty())
    //     {
    //         std::cout << "<" << fileName << ">: OK\n";
    //         return 0;
    //     }
    //     else
    //     {
    //         std::cout << "<" << fileName
    //                   << ">: Bracket mismatch detected for "
    //                   << stack.pop() << " in line number " << lineStack.pop() << "\n";
    //         return 1;
    //     }
    // }
};

#endif