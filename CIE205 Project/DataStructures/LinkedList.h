#pragma once
#include <iostream>
using namespace std;
template <typename T>
class LinkedList
{
public:
    class Node
    {
    public:
        T data;
        Node* next;

        explicit Node(const T& value) : data(value), next(0) {}
    };

    Node* head;

    LinkedList() : head(0), tail(0), size(0) {}
    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool isEmpty() const { return head == 0; }
    int size() const { return size  ; }

    void addFirst(const T& value)
    {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        if (tail == 0)
            tail = node;
        ++size;
    }

    void addLast(const T& value)
    {
        Node* node = new Node(value);
        if (tail != 0)
            tail->next = node;
        else
            head = node;
        tail = node;
        ++size;
    }

    bool removeAt(int index)
    {
        if (index < 0 || index >= size)
            return false;

        Node* previous = 0;
        Node* current = head;
        for (int i = 0; i < index; ++i)
        {
            previous = current;
            current = current->next;
        }

        if (previous != 0)
            previous->next = current->next;
        else
            head = current->next;
        if (tail == current)
            tail = previous;
        delete current;
        --size;
        return true;
    }

    void clear()
    {
        Node* current = head;
        while (current != 0)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = tail = 0;
        size = 0;
    }
        HEAD

private:
    Node * tail;
    int size;
};
