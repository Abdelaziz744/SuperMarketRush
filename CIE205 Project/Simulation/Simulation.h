#pragma once
#ifndef CIE205_SIMULATION_H
#define CIE205_SIMULATION_H

#include <string>
#include "../Counters/Counter.h"
#include "../Customers/Customers.h"
#include "../Events/Event.h"
#include "../Products/ProductCatalog.h"
#include "../DataStructures/PriorityQueue.h"
#include "../DataStructures/Stack.h"
#include "../Transactions/Transaction.h"
#include "../IO/OutputWriter.h"

enum class CounterType { Express, Standard };

class Simulation
{
private:
    LinkedList<Customer*> waitingRegular;
    PriorityQueue<Customer*> expressQueue;
    Stack<Transaction*> history;
    OutputWriter* output;
    int now;
    int nextTransactionNumber;
    int rejectedUnits;

    Customer* findCustomer(int id) const;
    Counter* chooseCounterForRegular() const;
    void processTimeStep();
    void finishCustomers();
    void openCounters();
    void executeEvents();
    void assignWaitingRegular();
    void autoEscalate();
    void assignCustomers();
    void handleEvent(Event* event);
    void startCustomer(Counter* counter, Customer* customer);
    void createTransaction(Customer* customer);
    void undoLastTransaction();
    bool removeWaitingCustomer(Customer* customer);
    bool hasWork() const;
    void printSnapshot() const;

public:
    int paymentDuration;
    int baggingDuration;
    int expressPerItemDuration;
    int standardPerItemDuration;
    int autoEscalationLimit;

    ProductCatalog products;
    LinkedList<Counter*> counters;
    LinkedList<Customer*> customers;
    LinkedList<Event*> events;

    Simulation();
    ~Simulation();
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void setConstants(int pay, int bag, int expressPerItem,
        int standardPerItem, int autoEscalation);
    bool addProduct(Product* product);
    void addCounter(CounterType type, int openTime, int breakAfter, int breakDuration);
    void addCustomer(Customer* customer);
    void addEvent(Event* event);
    bool run(const std::string& outputFile, bool interactive, std::string& error);
    void clear();

    int productCount() const { return products.size(); }
    int counterCount() const { return counters.size(); }
    int customerCount() const { return customers.size(); }
    int eventCount() const { return events.size(); }
};

#endif
