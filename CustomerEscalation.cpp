#include "CustomerEscalation.h"

int CustomerEscalation::autoEscalate(Queue<Customer*>* regularQueues,
                                     int numberOfQueues,
                                     IExpressQueue& expressQueue,
                                     int currentTime,
                                     int autoE) {
    if (!regularQueues || numberOfQueues <= 0) return 0;

    int moved = 0;
    for (int i = 0; i < numberOfQueues; ++i) {
        moved += regularQueues[i].removeIf(
            [&](Customer* customer) {
                if (!customer || customer->type != 'R' ||
                    customer->serviceStarted || customer->finished)
                    return false;

                if (currentTime - customer->checkInTime > autoE) {
                    customer->type = 'E';
                    customer->escalated = true;
                    expressQueue.enqueue(customer);
                    return true;
                }
                return false;
            });
    }
    return moved;
}

bool CustomerEscalation::manualEscalate(Queue<Customer*>* regularQueues,
                                        int numberOfQueues,
                                        IExpressQueue& expressQueue,
                                        int customerId) {
    if (!regularQueues || numberOfQueues <= 0) return false;

    for (int i = 0; i < numberOfQueues; ++i) {
        bool found = false;
        regularQueues[i].removeIf(
            [&](Customer* customer) {
                if (customer && customer->id == customerId &&
                    customer->type == 'R' &&
                    !customer->serviceStarted && !customer->finished) {
                    customer->type = 'E';
                    customer->escalated = true;
                    expressQueue.enqueue(customer);
                    found = true;
                    return true;
                }
                return false;
            });
        if (found) return true;
    }
    return false;
}
