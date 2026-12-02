#include "Simulation.h"

Simulation::Simulation()
    : paymentDuration(0), baggingDuration(0), expressPerItemDuration(0),
      standardPerItemDuration(0), autoEscalationLimit(0)
{
}

Simulation::~Simulation()
{
    clear();
}

void Simulation::setConstants(int pay, int bag, int expressPerItem,
                              int standardPerItem, int autoEscalation)
{
    paymentDuration = pay;
    baggingDuration = bag;
    expressPerItemDuration = expressPerItem;
    standardPerItemDuration = standardPerItem;
    autoEscalationLimit = autoEscalation;
}

bool Simulation::addProduct(Product* product) { return products.add(product); }

void Simulation::addCounter(CounterType type, int openTime, int breakAfter, int breakDuration)
{
    counters.append(new CounterData(counters.size() + 1, type, openTime,
                                    breakAfter, breakDuration));
}
void Simulation::addCustomer(Customer* customer) { customers.append(customer); }
void Simulation::addEvent(Event* event) { events.append(event); }

void Simulation::clear()
{
    LinkedList<Event*>::Node* eventNode = events.first();
    while (eventNode != 0)
    {
        delete eventNode->value;
        eventNode = eventNode->next;
    }
    events.clear();

    LinkedList<Customer*>::Node* customerNode = customers.first();
    while (customerNode != 0)
    {
        delete customerNode->value;
        customerNode = customerNode->next;
    }
    customers.clear();

    products.clear();

    LinkedList<CounterData*>::Node* counterNode = counters.first();
    while (counterNode != 0)
    {
        delete counterNode->value;
        counterNode = counterNode->next;
    }
    counters.clear();
    setConstants(0, 0, 0, 0, 0);
}
