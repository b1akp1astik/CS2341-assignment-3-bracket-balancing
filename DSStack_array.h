// Implement a stack based on an array.
#ifndef DSStack_array_H
#define DSStack_array_H

template <typename type>
class DSStack_array
{
private:
    // max size of stack
    static const size_t MAX_SIZE = 9999;
    // top index of stack
    size_t top;
    // size of stack (num of elements)
    size_t size;
    // array holding templated elements of stack
    type data[MAX_SIZE];

public:
    /// @brief default constructor
    DSStack_array()
        : top{-1}, size{top + 1} {};

    /// @brief is stack empty?
    /// @return bool t/f
    bool empty()
    {
        return top == -1;
    }

    /// @brief is stack full?
    /// @return bool t/f
    bool full()
    {
        return top == MAX_SIZE - 1;
    }

    /// @brief returns size of stack
    /// @return size of stack
    size_t size()
    {
        return size;
    }

    /// @brief return top elememt
    /// @return data at top of stack
    type top()
    {
        return data[top];
    }

    /// @brief add element to top of stack
    /// @param value what to add to stack
    void push(const type &value)
    {
        if (top < MAX_SIZE - 1)
            data[++top] = value;
        else
            throw std::runtime_error("Stack overflow");
    }

    /// @brief remove top element
    void pop()
    {
        if (is_empty()) throw std::runtime_error("Stack empty");

            --top;
    }

    /// @brief clears entire stack
    void clear()
    {
        top = -1;
    }

    /// @brief finds and returns index of given value, else returns -1
    /// @param value what to search for
    /// @return index of found value or -1
    size_t find(const type &value)
    {
        for (size_t i = top; i > -1; i--)
        {
            if (data[i] == value)
                return i;
        }
        return -1;
    }
};

#endif