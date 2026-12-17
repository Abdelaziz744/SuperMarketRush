#pragma once
#include <string>
#include "../Customers/Customers.h"
#include "../Counters/Counter.h"
#include "../DataStructures/LinkedList.h"
#include "../DataStructures/PriorityQueue.h"

class EscalationManager
{
public:
    
    static int computeExpressPriority(const Customer* customer)
    {
        if (customer == nullptr)
        {
            return 0;
        }
        return -(3 * customer->checkInTime + customer->numberOfItems);
    }
    static int autoEscalate(LinkedList<Counter*>& counters,
        PriorityQueue<Customer*>& expressQueue, int now, int autoE)
    {
        int moved = 0;

        for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
        {
            Counter* counter = node->data;
            if (counter == nullptr)
            {
                continue;
            }

            LinkedList<Customer*> toEscalate;
            counter->forEachQueuedCustomer([&](Customer* c)
                {
                    if (c != nullptr &&
                        c->state == CustomerState::Waiting &&
                        c->type == CustomerType::Regular &&
                        (now - c->checkInTime) > autoE)
                    {
                        toEscalate.addLast(c);
                    }
                });

            for (LinkedList<Customer*>::Node* eNode = toEscalate.head;
                eNode != nullptr; eNode = eNode->next)
            {
                Customer* customer = eNode->data;
                if (counter->removeCustomer(customer))
                {
                    customer->type = CustomerType::Express;
                    customer->wasAutomaticallyEscalated = true;
                    customer->escalationTime = now;

                    expressQueue.enqueue(customer, computeExpressPriority(customer));
                    moved++;
                }
            }
        }

        return moved;
    }
    static bool manualEscalate(Customer* customer,
        LinkedList<Counter*>& counters,
        PriorityQueue<Customer*>& expressQueue,
        int now,
        std::string& reason)
    {
        if (customer == nullptr)
        {
            reason = "customer not found";
            return false;
        }
        if (customer->state == CustomerState::InService)
        {
            reason = "customer already in service";
            return false;
        }
        if (customer->state == CustomerState::Done || customer->state == CustomerState::Undone)
        {
            reason = "customer already served";
            return false;
        }
        if (customer->state == CustomerState::Left)
        {
            reason = "customer already left";
            return false;
        }
        if (customer->state == CustomerState::Unserved)
        {
            reason = "customer already unserved";
            return false;
        }
        if (customer->type == CustomerType::Express)
        {
            reason = "customer is already Express";
            return false;
        }

        for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
        {
            Counter* counter = node->data;
            if (counter != nullptr && counter->removeCustomer(customer))
            {
                customer->type = CustomerType::Express;
                customer->wasManuallyEscalated = true;
                customer->escalationTime = now;

                expressQueue.enqueue(customer, computeExpressPriority(customer));
                reason.clear();
                return true;
            }
        }

        reason = "customer not found in any Regular queue";
        return false;
    }
};