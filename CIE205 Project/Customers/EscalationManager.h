#pragma once
#include "../DataStructures/LinkedList.h"

// ---------------------------------------------------------------------------
// EscalationManager
// Moves waiting Regular customers from a counter queue to the Express
// priority queue (automatic escalation, manual escalation) and removes a
// waiting customer from the middle of a queue (used by the Leave event too).
//
// The functions are templates, so this module does not depend on the final
// Customer / Express-queue classes. They only need this "contract":
//
//   Customer     : int  getId() const
//                  int  getCheckInTime() const
//                  void markEscalated(bool automatic)   // sets type = Express,
//                                                       // remembers auto/manual
//   ExpressQueue : void enqueue(Customer*)   // rename the call below if the
//                                            // priority queue uses insert/push
//
// A counter's regular queue is a LinkedList<Customer*> (front = head).
// Customers are only MOVED between structures, never copied.
//
// Caller responsibilities (checked by the simulation, not here):
//   - for the U event: ignore it if the customer is already Express or no
//     longer waiting;
//   - find the right queue (e.g. Customer stores its counter index).
// ---------------------------------------------------------------------------
class EscalationManager
{
public:
    // Order of operations step 4. Customers join a queue at their check-in
    // time, so the OLDEST waiting customer is always at the front: we only
    // look at the front until it is not over the limit -> O(k) for k moved.
    // Returns how many customers were escalated.
    template <typename Customer, typename ExpressQueue>
    static int autoEscalate(LinkedList<Customer*>& queue, int now, int autoE,
        ExpressQueue& expressQueue)
    {
        int moved = 0;

        while (queue.head != nullptr)
        {
            Customer* customer = queue.head->data;

            // Waiting time so far = now - check-in time.
            if (now - customer->getCheckInTime() <= autoE)
            {
                break;
            }

            queue.removeAt(0);
            customer->markEscalated(true);
            expressQueue.enqueue(customer);
            moved++;
        }

        return moved;
    }

    // Removes the customer with this ID from the queue (any position) and
    // returns it, or nullptr if it is not in this queue. O(n).
    // The customer object itself is NOT deleted.
    template <typename Customer>
    static Customer* removeCustomer(LinkedList<Customer*>& queue, int customerId)
    {
        int index = 0;
        typename LinkedList<Customer*>::Node* current = queue.head;

        while (current != nullptr)
        {
            if (current->data->getId() == customerId)
            {
                Customer* customer = current->data;
                queue.removeAt(index);
                return customer;
            }

            current = current->next;
            index++;
        }

        return nullptr;
    }

    // Urgent (U) event. Returns true if the customer was found and moved.
    template <typename Customer, typename ExpressQueue>
    static bool manualEscalate(LinkedList<Customer*>& queue, int customerId,
        ExpressQueue& expressQueue)
    {
        Customer* customer = removeCustomer(queue, customerId);

        if (customer == nullptr)
        {
            return false;
        }

        customer->markEscalated(false);
        expressQueue.enqueue(customer);
        return true;
    }
};
