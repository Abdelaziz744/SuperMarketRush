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

bool Simulation::addProduct(Product* product)
{
    if (product == 0) return false;
    if (products.addProduct(product)) return true;
    delete product;
    return false;
}

void Simulation::addCounter(CounterType type, int openTime, int breakAfter, int breakDuration)
{
    counters.addLast(new CounterData(counters.size() + 1, type, openTime,
        breakAfter, breakDuration));
}
void Simulation::addCustomer(Customer* customer) { customers.addLast(customer); }
void Simulation::addEvent(Event* event) { events.addLast(event); }

void Simulation::clear()
{
    LinkedList<Event*>::Node* eventNode = events.head;
    while (eventNode != 0)
    {
        delete eventNode->data;
        eventNode = eventNode->next;
    }
    events.clear();

    LinkedList<Customer*>::Node* customerNode = customers.head;
    while (customerNode != 0)
    {
        delete customerNode->data;
        customerNode = customerNode->next;
    }
    customers.clear();

    products.clear();

    LinkedList<CounterData*>::Node* counterNode = counters.head;
    while (counterNode != 0)
    {
        delete counterNode->data;
        counterNode = counterNode->next;
    }
    counters.clear();
    setConstants(0, 0, 0, 0, 0);
}
