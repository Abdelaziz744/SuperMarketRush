#ifndef EXPRESS_QUEUE_INTERFACE_H
#define EXPRESS_QUEUE_INTERFACE_H
#include "Customer.h"

// Adapter boundary: Ahmed's Express priority queue can implement this
// interface, or expose an adapter with the same enqueue(Customer*) method.
class IExpressQueue {
public:
    virtual ~IExpressQueue() {}
    virtual void enqueue(Customer* customer) = 0;
};
#endif
