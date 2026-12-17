#pragma once
#include <iostream>
#include <string>
#include "../Counters/Counter.h"
#include "../Customers/Customers.h"
#include "../DataStructures/LinkedList.h"
#include "../DataStructures/PriorityQueue.h"
#include "../Products/ProductCatalog.h"

class ConsoleView
{
public:
    static void printSnapshot(int timestep,
        const LinkedList<Counter*>& counters,
        const PriorityQueue<Customer*>& expressQueue,
        int doneCount,
        int transactionHistorySize,
        const ProductCatalog& catalog,
        int lowStockThreshold)
    {
        std::cout << "\n=== Timestep " << timestep << " ===\n";

        
        for (const LinkedList<Counter*>::Node* node = counters.head;
            node != nullptr; node = node->next)
        {
            const Counter* counter = node->data;
            if (counter == nullptr)
            {
                continue;
            }

            std::cout << "Counter " << counter->getID() << " ("
                << (counter->getType() == 'E' ? "Express" : "Standard") << "): ";

            switch (counter->getStatus())
            {
            case NOT_OPEN:
                std::cout << "not open yet (opens at t=" << counter->getOT() << ")";
                break;
            case FREE:
                std::cout << "free";
                break;
            case BUSY:
                std::cout << "busy with customer "
                    << (counter->getCurrentCustomer() ? counter->getCurrentCustomer()->id : -1)
                    << " until t=" << counter->getFreeAtTime();
                break;
            case ON_BREAK:
                std::cout << "on break until t=" << counter->getFreeAtTime();
                break;
            }
            std::cout << '\n';

            std::cout << "  Queue: ";
            bool anyQueued = false;
            counter->forEachQueuedCustomer([&](Customer* c)
                {
                    if (c != nullptr)
                    {
                        if (anyQueued) std::cout << ", ";
                        std::cout << '[' << c->id << ']';
                        anyQueued = true;
                    }
                });
            if (!anyQueued)
            {
                std::cout << "(empty)";
            }
            std::cout << '\n';
        }
        std::cout << "Waiting Express: ";
        bool anyExpress = false;
        expressQueue.forEach([&](Customer* c)
            {
                if (c != nullptr)
                {
                    if (anyExpress) std::cout << " ";
                    std::cout << '[' << c->id << " (" << c->numberOfItems << " items)]";
                    anyExpress = true;
                }
            });
        if (!anyExpress)
        {
            std::cout << "(none)";
        }
        std::cout << '\n';

        std::cout << "In-Service: ";
        bool anyInService = false;
        for (const LinkedList<Counter*>::Node* node = counters.head;
            node != nullptr; node = node->next)
        {
            const Counter* counter = node->data;
            if (counter != nullptr && counter->getStatus() == BUSY &&
                counter->getCurrentCustomer() != nullptr)
            {
                if (anyInService) std::cout << " ";
                std::cout << '[' << counter->getCurrentCustomer()->id
                    << " -> C" << counter->getID() << ']';
                anyInService = true;
            }
        }
        if (!anyInService)
        {
            std::cout << "(none)";
        }
        std::cout << '\n';

        std::cout << "Done so far: " << doneCount
            << " | Transactions: " << transactionHistorySize << '\n';

        // Zero and low stock products
        std::cout << "Zero stock: ";
        bool anyZero = false;
        for (const LinkedList<Product*>::Node* pNode = catalog.getHead();
            pNode != nullptr; pNode = pNode->next)
        {
            const Product* p = pNode->data;
            if (p != nullptr && p->getStock() == 0)
            {
                if (anyZero) std::cout << ", ";
                std::cout << p->getId() << " " << p->getName() << " (0)";
                anyZero = true;
            }
        }
        if (!anyZero)
        {
            std::cout << "(none)";
        }
        std::cout << '\n';

        std::cout << "Low stock (1.." << lowStockThreshold << "): ";
        bool anyLow = false;
        for (const LinkedList<Product*>::Node* pNode = catalog.getHead();
            pNode != nullptr; pNode = pNode->next)
        {
            const Product* p = pNode->data;
            if (p != nullptr && p->getStock() > 0 && p->getStock() <= lowStockThreshold)
            {
                if (anyLow) std::cout << ", ";
                std::cout << p->getId() << " " << p->getName()
                    << " (" << p->getStock() << ")";
                anyLow = true;
            }
        }
        if (!anyLow)
        {
            std::cout << "(none)";
        }
        std::cout << '\n';

        std::cout << "Press Enter to continue...";
        std::string line;
        std::getline(std::cin, line);
    }
};
