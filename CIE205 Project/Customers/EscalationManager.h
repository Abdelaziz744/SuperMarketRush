#pragma once
#include "../DataStructures/LinkedList.h"
class EscalationManager
{
public:
    template <typename Customer, typename ExpressQueue>
    static int autoEscalate(LinkedList<Customer*>& queue, int now, int autoE,
        ExpressQueue& expressQueue)
    {
        int moved = 0;

        while (queue.head != nullptr)
        {
            Customer* customer = queue.head->data;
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
