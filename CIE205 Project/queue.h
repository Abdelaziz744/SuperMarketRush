#pragma once
#ifndef CIE205_QUEUE_H
#define CIE205_QUEUE_H

// Linked FIFO queue for later regular-customer queues.
// It owns queue nodes only; pointer values remain owned by their model.
template <typename T>
class Queue
{
private:
    struct Node
    {
        T value;
        Node* next;
        explicit Node(const T& item) : value(item), next(0) {}
    };

    Node* front_;
    Node* rear_;
    int size_;

public:
    Queue() : front_(0), rear_(0), size_(0) {}
    ~Queue() { clear(); }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& value)
    {
        Node* node = new Node(value);
        if (rear_ != 0)
            rear_->next = node;
        else
            front_ = node;
        rear_ = node;
        ++size_;
    }

    bool dequeue(T& value)
    {
        if (front_ == 0)
            return false;
        Node* oldFront = front_;
        value = oldFront->value;
        front_ = oldFront->next;
        if (front_ == 0)
            rear_ = 0;
        delete oldFront;
        --size_;
        return true;
    }

    T* front()
    {
        return front_ == 0 ? 0 : &front_->value;
    }

    const T* front() const
    {
        return front_ == 0 ? 0 : &front_->value;
    }

    int size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear()
    {
        while (front_ != 0)
        {
            Node* next = front_->next;
            delete front_;
            front_ = next;
        }
        rear_ = 0;
        size_ = 0;
    }
};

#endif
