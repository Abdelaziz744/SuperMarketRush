#pragma once

template <typename T>
class PriorityQueue {
private:
	struct Node{
		T data;
		Node* next;
		int priority;
		Node(T val, int pr)
		{
			data = val;
			next = nullptr;
			priority = pr;
		}
	};
	Node* front;
	int size;
public:
	PriorityQueue() {
		front = nullptr;
		size = 0;
	}

	~PriorityQueue() {
		while (!this->isEmpty())
		{
			this->dequeue();
		}
	}

	bool isEmpty() const {
		return front == nullptr;
	}

	void enqueue(T value, int priority) {
		Node* newNode = new Node(value, priority);
		if (isEmpty() || priority > front->priority)
		{
			newNode->next = front;
			front = newNode;
		}
		else
		{
			Node* current = front;
			while (current->next != nullptr && current->next->priority >= priority)
			{
				current = current->next;
			}
			newNode->next = current->next;
			current->next = newNode;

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