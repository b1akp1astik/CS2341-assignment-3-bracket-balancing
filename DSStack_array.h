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
    int top_index;
    // size of stack (num of elements)
    int sizeOf;
    // array holding templated elements of stack
    type data[MAX_SIZE];

public:
    /// @brief default constructor
    DSStack_array<type>()
        : top_index{-1}, sizeOf{top_index + 1} {};

    /// @brief is stack empty? O(1)
    /// @return bool t/f
    bool empty()
    {
        return top_index == -1;
    }

    /// @brief is stack full? O(1)
    /// @return bool t/f
    bool full()
    {
        return top_index == (MAX_SIZE - 1);
    }

    /// @brief returns size of stack O(1)
    /// @return size of stack
    int size()
    {
        return sizeOf;
    }

    /// @brief return top element O(1)
    /// @return data at top of stack
    type top()
    {
        return data[top_index];
    }

    /// @brief add element to top of stack O(1)
    /// @param value what to add to stack
    void push(const type &value)
    {
        if (!full())
        {
            data[++top_index] = value;
        }
        else
        {
            throw std::runtime_error("Stack overflow");
        }
    }

    /// @brief remove top element O(1)
    type pop()
    {
        if (empty())
            throw std::runtime_error("Stack empty");
        type tmp = top();
        --top_index;
        return tmp;
    }

    /// @brief clears entire stack O(1)
    void clear()
    {
        top_index = -1;
    }

    /// @brief finds and returns index of given value, else returns -1 O(n)
    /// @param value what to search for
    /// @return index of found value or -1
    int find(const type &value)
    {
        for (int i = top_index; i > -1; i--)
        {
            if (data[i] == value)
                return i;
        }
        return -1;
    }
};

#endif