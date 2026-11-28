#ifndef CUSTOMER_ESCALATION_H
#define CUSTOMER_ESCALATION_H
#include "Queue.h"
#include "Customer.h"
#include "ExpressQueueInterface.h"

class CustomerEscalation {
public:
    // Checks every Regular queue and moves customers whose waiting time
    // strictly exceeds AutoE. The original timestamp and item count stay intact.
    static int autoEscalate(Queue<Customer*>* regularQueues,
                            int numberOfQueues,
                            IExpressQueue& expressQueue,
                            int currentTime,
                            int autoE);

    // Moves a waiting Regular customer with the requested ID.
    // Returns true only when a customer was actually moved.
    static bool manualEscalate(Queue<Customer*>* regularQueues,
                               int numberOfQueues,
                               IExpressQueue& expressQueue,
                               int customerId);
};
#endif
