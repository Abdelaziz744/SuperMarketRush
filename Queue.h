#ifndef QUEUE_H
#define QUEUE_H
#include "LinkedList.h"

template <typename T>
class Queue {
private:
    LinkedList<T> items;
    Queue(const Queue&);
    Queue& operator=(const Queue&);
public:
    Queue() {}
    bool isEmpty() const { return items.isEmpty(); }
    int size() const { return items.size(); }
    void enqueue(const T& value) { items.pushBack(value); }
    bool dequeue(T& value) { return items.popFront(value); }
    bool remove(const T& value) { return items.removeFirst(value); }

    template <typename Predicate>
    int removeIf(Predicate predicate) { return items.removeIf(predicate); }

    template <typename Function>
    void forEach(Function function) const { items.forEach(function); }
};
#endif
