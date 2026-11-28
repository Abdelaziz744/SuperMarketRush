#include <iostream>
#include "Queue.h"
using namespace std;

struct Customer
{
    int id;
    int waitingTime;
};

int main()
{
    Customer c1 = { 1, 2 };
    Customer c2 = { 2, 8 };
    Customer c3 = { 3, 4 };

    Queue<Customer*> regularQueue;
    Queue<Customer*> expressQueue;

    regularQueue.enqueue(&c1);
    regularQueue.enqueue(&c2);
    regularQueue.enqueue(&c3);

    int autoEscalationTime = 5;

    regularQueue.removeIf([&](Customer* c)
        {
            if (c->waitingTime > autoEscalationTime)
            {
                expressQueue.enqueue(c);
                return true;
            }

            return false;
        });

    cout << "Regular Queue:" << endl;

    regularQueue.forEach([](Customer* c)
        {
            cout << c->id << " ";
        });

    cout << "\nExpress Queue:" << endl;

    expressQueue.forEach([](Customer* c)
        {
            cout << c->id << " ";
        });

    return 0;
}