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

        Node(T value)
        {
            data = value;
            next = nullptr;
        }
    };

    Node* head;

    LinkedList()
    {
        head = nullptr;
    }

    // Prevent unsafe copying of the list.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList()
    {
        clear();
    }

    bool isEmpty()
    {
        return head == nullptr;
    }

    int size()
    {
        int count = 0;
        Node* current = head;

        while (current != nullptr)
        {
            count++;
            current = current->next;
        }

        return count;
    }

    void addFirst(T value)
    {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void addLast(T value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = newNode;
            return;
        }

        Node* current = head;

        while (current->next != nullptr)
        {
            current = current->next;
        }

        current->next = newNode;
    }

    bool removeAt(int index)
    {
        if (index < 0 || head == nullptr)
        {
            return false;
        }

        if (index == 0)
        {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
            return true;
        }

        Node* current = head;

        for (int i = 0; i < index - 1; i++)
        {
            if (current->next == nullptr)
            {
                return false;
            }

            current = current->next;
        }

        if (current->next == nullptr)
        {
            return false;
        }

        Node* nodeToDelete = current->next;
        current->next = nodeToDelete->next;
        delete nodeToDelete;
        return true;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }
    }
};