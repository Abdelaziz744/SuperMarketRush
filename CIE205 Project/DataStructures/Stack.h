template <typename T>
class Stack
{
private:
    struct Node
    {
        T data;
        Node* next;
    };

    Node* topNode;
    int count;

public:
    Stack()
    {
        topNode = nullptr;
        count = 0;
    }

    ~Stack()
    {
        while (topNode != nullptr)
        {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    void push(T value)
    {
        Node* newNode = new Node;

        newNode->data = value;
        newNode->next = topNode;

        topNode = newNode;
        count++;
    }

    bool pop(T& value)
    {
        if (topNode == nullptr)
        {
            return false;
        }

        Node* temp = topNode;

        value = temp->data;
        topNode = topNode->next;

        delete temp;
        count--;

        return true;
    }

    bool peek(T& value)
    {
        if (topNode == nullptr)
        {
            return false;
        }

        value = topNode->data;
        return true;
    }

    bool isEmpty() const
    {
        return topNode == nullptr;
    }

    int size() const
    {
        return count;
    }
};
