#pragma once
#include "LinkedList.h"

template <typename T>
class Queue {
	using Node = typename LinkedList<T>::Node;
private:
	Node* front;
	Node* rear;
	int size;
public:
	Queue() {
		front = nullptr;
		rear = nullptr;
		size = 0;
	}

	~Queue() {
		while (!this->isEmpty())
		{
			this->dequeue();
		}
	}

	bool isEmpty() const {
		return front == nullptr;
	}

	void enqueue(T value){
		Node* newNode = new Node(value);
		if (isEmpty())
		{
			front = newNode;
			rear = newNode;
		}
		else
		{
			rear->next = newNode;
			rear = newNode;
		}
		size++;
	}

	void dequeue() {
		if (isEmpty())
		{
			return;
		}
		Node* temp = front;
		front = front->next;
		delete temp;
		size--;
		if (front == nullptr)
		{
			rear = nullptr;
		}
	}

	T Front() const {
		if (isEmpty())
		{
			return T();
		}
		else { return front->data; }
	}
	int Size() const { return size; }

	bool removeTarget(T target)
	{
		if (isEmpty()) {
			return false;
		}

		if (front->data == target) {
			this->dequeue();
			return true;
		}
		
		Node* prev = front;
		Node* current = front->next;
		while (current != nullptr) {
			if (current->data == target) {
				prev->next = current->next;
				if (current == rear) {
					rear = prev;
				}
				delete current;
				size--;
				return true;
			}
			prev = current;
			current = current->next;
		}
	
		return false;
	}
	template <typename Func>
	void forEach(Func fn) const
	{
		const Node* current = front;
		while (current != nullptr)
		{
			fn(current->data);
			current = current->next;
		}
	}
};