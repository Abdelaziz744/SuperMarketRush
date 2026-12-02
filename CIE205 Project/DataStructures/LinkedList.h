#pragma once
#include <iostream>
using namespace std;

#ifndef CIE205_LINKED_LIST_H
#define CIE205_LINKED_LIST_H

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

    LinkedList() : head(0), tail_(0), size_(0) {}
    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool isEmpty() const { return head == 0; }
    int size() const { return size_; }

    void addFirst(const T& value)
    {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        if (tail_ == 0)
            tail_ = node;
        ++size_;
    }

    void addLast(const T& value)
    {
        Node* node = new Node(value);
        if (tail_ != 0)
            tail_->next = node;
        else
            head = node;
        tail_ = node;
        ++size_;
    }

    bool removeAt(int index)
    {
        if (index < 0 || index >= size_)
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
        if (tail_ == current)
            tail_ = previous;
        delete current;
        --size_;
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
        head = tail_ = 0;
        size_ = 0;
    }

private:
    Node* tail_;
    int size_;
};

#endif
