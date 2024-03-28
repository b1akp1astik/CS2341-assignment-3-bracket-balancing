#ifndef DSList_H
#define DSList_H

/**
 * @brief Singly-linked list that uses positions and has a stack interface
 *
 * Implement all described functions and provide a test program using CATCH2
 *
 * @tparam Object
 */
template <typename Object>
class DSList
{
private:
    /**
     * @brief The nested Node data structure
     *
     * struct is in C++ a class with all public members
     */
    struct Node
    {
        Object data;
        Node *next;

        Node(const Object &d = Object{}, Node *n = nullptr)
            : data{d}, next{n} {};
    };

    Node *head;

public:
    // You need to implement at least:
    // Default constructor
    DSList<Object>()
        : head{nullptr} {}

    // Rule-of-3
    // copy constructor
    DSList<Object>(const DSList<Object> &rhs)
        : head{nullptr}
    {
        // check for empty list
        if (rhs.head == nullptr)
            return;

        // copy first node
        Node *rhs_curr = rhs.head;
        Node *lhs_curr = head = new Node{rhs_curr->data, nullptr};
        rhs_curr = rhs_curr->next;

        // copy rest of list
        while (rhs_curr != nullptr)
        {
            lhs_curr = lhs_curr->next = new Node{rhs_curr->data, nullptr};
            rhs_curr = rhs_curr->next;
        }
    }

    // equals assignment operator
    DSList<Object> &operator=(const DSList<Object> &rhs)
    {
        DSList<Object> copy(rhs); // create a copy of rhs
        std::swap(*this, copy);   // swap this with copy
        return *this;             // return new this and destroy copy
    }

    // destructor
    ~DSList()
    {
        clear();
    }

    // size
    size_t size()
    {
        size_t size = 0;
        Node *current = head;

        while (current != nullptr)
        {
            size++;
            current = current->next;
        }

        return size;
    }

    /// @brief is the list empty? O(1)
    /// @return bool t if list empty, else f
    bool empty()
    {
        return head == nullptr;
    }

    // clear the whole list
    void clear()
    {
        while (!empty())
        {
            pop_front();
        }
    }

    // find an element with a specific value (and return the position. First element in list is pos 0). Not found returns -1.
    int find(const Object &value)
    {

        Node *current = head;
        int pos = 0;
        while (current != nullptr)
        {
            if (current->data == value)
                return pos;
            current = current->next;
            pos++;
        }
        return -1;
    }

    /// @brief insert at the beginning of the list (push_front). O(1)
    /// @param value to push to front of list
    void push_front(const Object &value)
    {
        Node *n = new Node(value, head);
        head = n;
    }

    // insert at the end of the list (push_back).
    void push_back(const Object &value)
    {

        if (empty())
        {
            push_front(value);
            return;
        }

        Node *n = new Node(value, nullptr);

        Node *current = head;

        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = n;
    }

    /// @brief remove the first element(pop_front) O(1)
    /// @return value that was held in front node
    Object pop_front()
    {
        if (empty())
            throw std::runtime_error("stack is empty");

        Node *tempNode = head;
        head = head->next;
        Object temp = tempNode->data;
        delete tempNode;
        return temp;
    }

    // remove the last element (pop_back)
    Object pop_back()
    {
        if (empty())
            throw std::runtime_error("stack is empty");

        Node *current = head;
        Node *previous = nullptr;

        while (current->next != nullptr)
        {
            previous = current;
            current = current->next;
        }
        if (previous == nullptr)
            head = nullptr;
        else
            previous->next = nullptr;
        Object temp = current->data;
        delete current;
        return temp;
    }

    /// @brief getter for data in head O(1)
    /// @return returns value of head data
    Object get_head_data()
    {
        if (empty())
            throw std::runtime_error("stack is empty");
        return head->data;
    }
};

#endif
