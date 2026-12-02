#ifndef CIE205_LINKED_LIST_H
#define CIE205_LINKED_LIST_H

// A small singly linked list used by the project instead of an STL container.
// The list owns its nodes, but never owns pointer values stored in those nodes.
template <typename T>
class LinkedList
{
public:
    struct Node
    {
        T value;
        Node* next;

        explicit Node(const T& item) : value(item), next(0) {}
    };

    LinkedList() : first_(0), last_(0), size_(0) {}
    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void append(const T& value)
    {
        Node* node = new Node(value);
        if (last_ != 0)
            last_->next = node;
        else
            first_ = node;
        last_ = node;
        ++size_;
    }

    bool removeAt(int index, T& removed)
    {
        if (index < 0 || index >= size_)
            return false;

        Node* previous = 0;
        Node* current = first_;
        for (int i = 0; i < index; ++i)
        {
            previous = current;
            current = current->next;
        }

        if (previous != 0)
            previous->next = current->next;
        else
            first_ = current->next;
        if (last_ == current)
            last_ = previous;

        removed = current->value;
        delete current;
        --size_;
        return true;
    }

    T* at(int index)
    {
        Node* node = nodeAt(index);
        return node == 0 ? 0 : &node->value;
    }

    const T* at(int index) const
    {
        const Node* node = nodeAt(index);
        return node == 0 ? 0 : &node->value;
    }

    Node* first() { return first_; }
    const Node* first() const { return first_; }
    int size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear()
    {
        Node* current = first_;
        while (current != 0)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }
        first_ = last_ = 0;
        size_ = 0;
    }

private:
    Node* first_;
    Node* last_;
    int size_;

    Node* nodeAt(int index)
    {
        if (index < 0 || index >= size_)
            return 0;
        Node* current = first_;
        for (int i = 0; i < index; ++i)
            current = current->next;
        return current;
    }

    const Node* nodeAt(int index) const
    {
        if (index < 0 || index >= size_)
            return 0;
        const Node* current = first_;
        for (int i = 0; i < index; ++i)
            current = current->next;
        return current;
    }
};

#endif
