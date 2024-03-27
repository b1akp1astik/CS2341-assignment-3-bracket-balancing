// Implement a stack based on an array.
#ifndef DSStack_list_H
#define DSStack_list_H
#include "DSList.h"

template <typename type>
class DSStack_list
{
private:
    DSList<type> stack;

public:
    /// @brief default constructor
    DSStack_list<type>() {}

    /// @brief is stack empty?
    /// @return bool t/f
    bool empty()
    {
        return stack.empty();
    }

    /// @brief returns size of stack
    /// @return size of stack
    size_t size()
    {
        return stack.size();
    }

    /// @brief return top elememt
    /// @return data at top of stack
    type top()
    {
        return stack.get_head_data();
    }

    /// @brief add element to top of stack
    /// @param value what to add to stack
    void push(const type &value)
    {
        stack.push_front(value);
    }

    /// @brief remove top element
    type pop()
    {
        if (empty())
        {
            throw std::runtime_error("Stack empty");
        }

        return stack.pop_front();
    }

    /// @brief clears entire stack
    void clear()
    {
        stack.clear();
    }

    /// @brief finds and returns index of given value, else returns -1
    /// @param value what to search for
    /// @return index of found value or -1
    size_t find(const type &value)
    {
        return stack.find(value);
    }
};

#endif