#ifndef CIE205_SIMULATION_H
#define CIE205_SIMULATION_H

#include <string>

#include "DataStructures/LinkedList.h"
#include "Customers.h"
#include "Event.h"
#include "Products/ProductCatalog.h"

enum class CounterType { Express, Standard };

// Startup configuration only; checkout behavior is added in the next checkpoint.
struct CounterData
{
    int number;
    CounterType type;
    int openTime;
    int breakAfter;
    int breakDuration;

    CounterData(int counterNumber, CounterType counterType, int openingTime,
        int customersPerBreak, int breakLength)
        : number(counterNumber), type(counterType), openTime(openingTime),
        breakAfter(customersPerBreak), breakDuration(breakLength) {
    }
};

// Checkpoint 1 state container only: no time-step or customer-serving logic.
class Simulation
{
public:
    int paymentDuration;
    int baggingDuration;
    int expressPerItemDuration;
    int standardPerItemDuration;
    int autoEscalationLimit;

    ProductCatalog products;
    LinkedList<CounterData*> counters;
    LinkedList<Customer*> customers;
    LinkedList<Event*> events;

    Simulation();
    ~Simulation();

    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void setConstants(int pay, int bag, int expressPerItem,
        int standardPerItem, int autoEscalation);
    bool addProduct(int id, const std::string& name, const std::string& category,
        int price, int stock);
    void addCounter(CounterType type, int openTime, int breakAfter, int breakDuration);
    void addCustomer(Customer* customer);
    void addEvent(Event* event);
    void clear();

    int productCount() const { return products.size(); }
    int counterCount() const { return counters.size(); }
    int customerCount() const { return customers.size(); }
    int eventCount() const { return events.size(); }
};

#endif
