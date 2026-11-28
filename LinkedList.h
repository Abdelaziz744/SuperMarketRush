#ifndef LINKED_LIST_H
#define LINKED_LIST_H

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int count;

    LinkedList(const LinkedList&);
    LinkedList& operator=(const LinkedList&);

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedList() { clear(); }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (!tail) head = tail = node;
        else { tail->next = node; tail = node; }
        ++count;
    }

    void pushFront(const T& value) {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        if (!tail) tail = node;
        ++count;
    }

    bool popFront(T& result) {
        if (!head) return false;
        Node* old = head;
        result = old->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete old;
        --count;
        return true;
    }

    bool removeFirst(const T& value) {
        Node* current = head;
        Node* previous = nullptr;
        while (current) {
            if (current->data == value) {
                if (previous) previous->next = current->next;
                else head = current->next;
                if (tail == current) tail = previous;
                delete current;
                --count;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    template <typename Predicate>
    int removeIf(Predicate predicate) {
        int removed = 0;
        Node* current = head;
        Node* previous = nullptr;
        while (current) {
            if (predicate(current->data)) {
                Node* doomed = current;
                current = current->next;
                if (previous) previous->next = current;
                else head = current;
                if (tail == doomed) tail = previous;
                delete doomed;
                --count;
                ++removed;
            } else {
                previous = current;
                current = current->next;
            }
        }
        return removed;
    }

    template <typename Function>
    void forEach(Function function) const {
        const Node* current = head;
        while (current) {
            function(current->data);
            current = current->next;
        }
    }

    void clear() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = tail = nullptr;
        count = 0;
    }
};
#endif
