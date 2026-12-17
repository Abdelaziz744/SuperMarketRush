#include "Simulation.h"
#include "../Counters/ExpressCounter.h"
#include "../Counters/StandardCounter.h"
#include "../Customers/EscalationManager.h"
#include "../IO/ConsoleView.h"
#include "../Products/ProductReport.h"

// #Mohamed Magdy Abuelsoud
Simulation::Simulation()
    : output(nullptr), now(0), nextTransactionNumber(1), rejectedUnits(0),
    paymentDuration(0), baggingDuration(0), expressPerItemDuration(0),
    standardPerItemDuration(0), autoEscalationLimit(0)
{
}

// #Mohamed Magdy Abuelsoud
Simulation::~Simulation()
{
    clear();
}

// #Mohamed Magdy Abuelsoud
void Simulation::setConstants(int pay, int bag, int expressPerItem,
    int standardPerItem, int autoEscalation)
{
    paymentDuration = pay;
    baggingDuration = bag;
    expressPerItemDuration = expressPerItem;
    standardPerItemDuration = standardPerItem;
    autoEscalationLimit = autoEscalation;
}

// #Ahmed Ismail
bool Simulation::addProduct(Product* product)
{
    if (product == nullptr) return false;
    if (products.addProduct(product)) return true;
    delete product;
    return false;
}

// #Mohamed Magdy Abuelsoud
void Simulation::addCounter(CounterType type, int openTime, int breakAfter, int breakDuration)
{
    Counter* counter = type == CounterType::Express
        ? static_cast<Counter*>(new ExpressCounter(counters.size() + 1,
            openTime, breakAfter, breakDuration))
        : static_cast<Counter*>(new StandardCounter(counters.size() + 1,
            openTime, breakAfter, breakDuration));
    counters.addLast(counter);
}

// #Mohamed Magdy Abuelsoud
void Simulation::addCustomer(Customer* customer)
{
    if (customer != nullptr) customers.addLast(customer);
}

// #Mohamed Magdy Abuelsoud
void Simulation::addEvent(Event* event)
{
    if (event != nullptr) events.addLast(event);
}

// #Mohamed Magdy Abuelsoud
Customer* Simulation::findCustomer(int id) const
{
    for (LinkedList<Customer*>::Node* node = customers.head; node != nullptr; node = node->next)
        if (node->data->id == id) return node->data;
    return nullptr;
}

// #Ahmed Ismail
Counter* Simulation::chooseCounterForRegular() const
{
    Counter* best = nullptr;
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
    {
        Counter* candidate = node->data;
        if (candidate->getStatus() == NOT_OPEN) continue;
        if (best == nullptr || candidate->getLoad() < best->getLoad() ||
            (candidate->getLoad() == best->getLoad() &&
                (candidate->getType() != best->getType()
                    ? candidate->getType() == 'S'
                    : candidate->getID() < best->getID())))
            best = candidate;
    }
    return best;
}

// #Mohamed Magdy Abuelsoud
void Simulation::finishCustomers()
{
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
    {
        Counter* counter = node->data;
        Customer* customer = counter->getCurrentCustomer();
        if (customer != nullptr && counter->getFreeAtTime() == now)
        {
            customer->state = CustomerState::Done;
            createTransaction(customer);
            counter->finishService(now);
        }
    }
}

// #Mohamed Magdy Abuelsoud
void Simulation::openCounters()
{
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
    {
        node->data->openAt(now);
        node->data->endBreakAt(now);
    }
}

// #Mohamed Magdy Abuelsoud
void Simulation::assignWaitingRegular()
{
    while (waitingRegular.head != nullptr)
    {
        Counter* counter = chooseCounterForRegular();
        if (counter == nullptr) return;
        Customer* customer = waitingRegular.head->data;
        waitingRegular.removeAt(0);
        counter->enqueueCustomer(customer);
    }
}

// #Ahmed Ismail
void Simulation::autoEscalate()
{
    int index = 0;
    LinkedList<Customer*>::Node* node = waitingRegular.head;
    while (node != nullptr)
    {
        if (now - node->data->checkInTime > autoEscalationLimit)
        {
            Customer* customer = node->data;
            waitingRegular.removeAt(index);
            customer->type = CustomerType::Express;
            customer->wasAutomaticallyEscalated = true;
            customer->escalationTime = now;
            expressQueue.enqueue(customer, EscalationManager::computeExpressPriority(customer));
            node = waitingRegular.head;
            index = 0;
        }
        else
        {
            node = node->next;
            ++index;
        }
    }
    EscalationManager::autoEscalate(counters, expressQueue, now, autoEscalationLimit);
}

// #Ahmed Ismail
void Simulation::startCustomer(Counter* counter, Customer* customer)
{
    products.fulfillCart(customer->cart, customer->acceptedLines,
        customer->acceptedItemCount, customer->rejectedUnits, customer->billTotal);
    rejectedUnits += customer->rejectedUnits;
    if (customer->acceptedItemCount == 0)
    {
        customer->state = CustomerState::Unserved;
        return;
    }
    customer->state = CustomerState::InService;
    customer->counterId = counter->getID();
    customer->serviceStartTime = now;
    customer->waitingTime = now - customer->checkInTime;
    int perItem = counter->getType() == 'E'
        ? expressPerItemDuration : standardPerItemDuration;
    customer->serviceTime = counter->calculateServiceTime(
        customer->acceptedItemCount, paymentDuration, baggingDuration, perItem);
    customer->finishTime = now + customer->serviceTime;
    counter->startService(customer, customer->finishTime);
}

// #Ahmed Ismail
void Simulation::assignCustomers()
{
    for (char type = 'E'; type <= 'S'; ++type)
    {
        for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
        {
            Counter* counter = node->data;
            if (!counter->isAvailable() || counter->getType() != type) continue;
            while (!expressQueue.isEmpty())
            {
                Customer* customer = expressQueue.Front();
                expressQueue.dequeue();
                startCustomer(counter, customer);
                if (customer->state == CustomerState::InService) break;
            }
        }
    }
    if (!expressQueue.isEmpty()) return;
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
    {
        Counter* counter = node->data;
        if (!counter->isAvailable()) continue;
        while (counter->getQueueSize() > 0)
        {
            Customer* customer = counter->dequeueCustomer();
            startCustomer(counter, customer);
            if (customer->state == CustomerState::InService) break;
        }
    }
}

// #Ahmed Ismail
bool Simulation::removeWaitingCustomer(Customer* customer)
{
    if (customer == nullptr) return false;
    int index = 0;
    for (LinkedList<Customer*>::Node* node = waitingRegular.head; node != nullptr; node = node->next, ++index)
    {
        if (node->data == customer)
        {
            waitingRegular.removeAt(index);
            return true;
        }
    }
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
        if (node->data->removeCustomer(customer)) return true;
    return expressQueue.removeTarget(customer);
}

// #Ahmed Ismail
void Simulation::createTransaction(Customer* customer)
{
    Transaction* transaction = new Transaction(nextTransactionNumber++,
        customer->id, customer->counterId, customer->finishTime);
    for (LinkedList<FulfilledLine>::Node* node = customer->acceptedLines.head;
        node != nullptr; node = node->next)
        transaction->addAcceptedLine(node->data);
    history.push(transaction);
    if (output != nullptr)
        output->addCustomerRecord(customer->finishTime, customer->id,
            customer->checkInTime, customer->waitingTime, customer->serviceTime,
            customer->acceptedItemCount, customer->billTotal);
}

// #Ahmed Ismail
void Simulation::undoLastTransaction()
{
    Transaction* transaction = nullptr;
    if (!history.pop(transaction))
    {
        output->addLog(now, "UNDO ignored: history is empty");
        return;
    }
    for (LinkedList<AcceptedLine>::Node* node = transaction->getAcceptedLines();
        node != nullptr; node = node->next)
    {
        if (!products.restoreStockForUndo(node->data.productId, node->data.quantity))
            output->addLog(now, "UNDO discarded returned units for removed product " +
                std::to_string(node->data.productId));
    }
    Customer* customer = findCustomer(transaction->getCustomerId());
    if (customer != nullptr) customer->state = CustomerState::Undone;
    output->markUndone(transaction->getCustomerId());
    delete transaction;
}

// #Mohamed Magdy Abuelsoud
void Simulation::handleEvent(Event* event)
{
    if (event->type == EventType::CheckIn)
    {
        Customer* customer = event->customer;
        if (customer->type == CustomerType::Express)
            expressQueue.enqueue(customer, EscalationManager::computeExpressPriority(customer));
        else
        {
            Counter* counter = chooseCounterForRegular();
            if (counter != nullptr) counter->enqueueCustomer(customer);
            else waitingRegular.addLast(customer);
        }
        return;
    }
    Customer* customer = findCustomer(event->customerId);
    if (event->type == EventType::Leave)
    {
        if (customer != nullptr && customer->state == CustomerState::Waiting && removeWaitingCustomer(customer))
            customer->state = CustomerState::Left;
        return;
    }
    if (event->type == EventType::Urgent)
    {
        std::string reason;
        bool moved = false;
        if (customer != nullptr && customer->type == CustomerType::Regular &&
            removeWaitingCustomer(customer))
        {
            customer->type = CustomerType::Express;
            customer->wasManuallyEscalated = true;
            customer->escalationTime = now;
            expressQueue.enqueue(customer, EscalationManager::computeExpressPriority(customer));
            moved = true;
        }
        if (!moved) reason = "customer is not waiting in a Regular queue";
        output->addLog(now, moved ? "URGENT -> escalated" : "URGENT -> ignored: " + reason);
        return;
    }
    if (event->type == EventType::Undo) { undoLastTransaction(); return; }
    bool ok = false;
    if (event->type == EventType::AddProduct)
        ok = products.addProduct(event->productId, event->name, event->category, event->price, event->stock);
    else if (event->type == EventType::DeleteProduct) ok = products.removeById(event->productId);
    else if (event->type == EventType::UpdateProduct) ok = products.updateProduct(event->productId, event->price, event->stock);
    else if (event->type == EventType::RestockProduct) ok = products.restockProduct(event->productId, event->quantity);
    else if (event->type == EventType::FindById) ok = products.findById(event->productId) != nullptr;
    else if (event->type == EventType::FindByName) ok = products.findByName(event->name) != nullptr;
    else if (event->type == EventType::SortReport)
    {
        int count = 0;
        Product** sorted = ProductReport::buildSortedArray(products,
            event->sortKey == SortKey::Price ? 'P' : 'S',
            event->sortOrder == SortOrder::Ascending, count);
        output->addSortReport(now, event->sortKey == SortKey::Price ? 'P' : 'S',
            event->sortOrder == SortOrder::Ascending, sorted, count);
        delete[] sorted;
        return;
    }
    output->addLog(now, ok ? "product operation -> OK" : "product operation -> rejected");
}

// #Mohamed Magdy Abuelsoud
void Simulation::executeEvents()
{
    for (LinkedList<Event*>::Node* node = events.head; node != nullptr; node = node->next)
        if (!node->data->processed && node->data->timestamp == now)
        {
            handleEvent(node->data);
            node->data->processed = true;
        }
}

// #Mohamed Magdy Abuelsoud
void Simulation::processTimeStep()
{
    finishCustomers();
    openCounters();
    executeEvents();
    autoEscalate();
    // Customers held here because every counter was still closed must first
    // have a chance to auto-escalate, then join a counter queue.
    assignWaitingRegular();
    assignCustomers();
}

// #Mohamed Magdy Abuelsoud
bool Simulation::hasWork() const
{
    for (LinkedList<Event*>::Node* node = events.head; node != nullptr; node = node->next)
        if (!node->data->processed) return true;
    if (waitingRegular.head != nullptr || !expressQueue.isEmpty()) return true;
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
        if (node->data->getCurrentCustomer() != nullptr || node->data->getQueueSize() > 0) return true;
    return false;
}

// #Ahmed Ismail
void Simulation::printSnapshot() const
{
    int done = 0;
    for (LinkedList<Customer*>::Node* node = customers.head; node != nullptr; node = node->next)
        if (node->data->state == CustomerState::Done || node->data->state == CustomerState::Undone) ++done;
    ConsoleView::printSnapshot(now, counters, expressQueue, done, history.size(), products, 5);
}

// #Mohamed Magdy Abuelsoud
bool Simulation::run(const std::string& outputFile, bool interactive, std::string& error)
{
    error.clear();
    output = new OutputWriter();
    int guard = 0;
    while (hasWork())
    {
        processTimeStep();
        if (interactive) printSnapshot();
        ++now;
        if (++guard > 1000000) { error = "Simulation time limit exceeded."; delete output; output = nullptr; return false; }
    }
    SimulationStats stats;
    stats.totalCustomers = customers.size();
    for (LinkedList<Customer*>::Node* node = customers.head; node != nullptr; node = node->next)
    {
        if (node->data->checkInType == CustomerType::Express) ++stats.expressCustomers;
        else ++stats.regularCustomers;
        if (node->data->state == CustomerState::Unserved) ++stats.unservedCustomers;
        if (node->data->state == CustomerState::Left) ++stats.leftCustomers;
        if (node->data->wasAutomaticallyEscalated) ++stats.autoEscalatedCount;
    }
    stats.totalCounters = counters.size();
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next)
        if (node->data->getType() == 'E') ++stats.expressCounters; else ++stats.standardCounters;
    stats.rejectedUnits = rejectedUnits;
    int zeroCount = 0;
    for (const LinkedList<Product*>::Node* node = products.getHead(); node != nullptr; node = node->next)
        if (node->data->getStock() == 0) ++zeroCount;
    Product** zeroProducts = zeroCount == 0 ? nullptr : new Product*[zeroCount];
    int index = 0;
    for (const LinkedList<Product*>::Node* node = products.getHead(); node != nullptr; node = node->next)
        if (node->data->getStock() == 0) zeroProducts[index++] = node->data;
    bool ok = output->writeToFile(outputFile, stats, zeroProducts, zeroCount);
    delete[] zeroProducts;
    delete output;
    output = nullptr;
    if (!ok) error = "Could not write output file.";
    return ok;
}

// #Mohamed Magdy Abuelsoud
void Simulation::clear()
{
    Transaction* transaction = nullptr;
    while (history.pop(transaction)) delete transaction;
    for (LinkedList<Event*>::Node* node = events.head; node != nullptr; node = node->next) delete node->data;
    events.clear();
    for (LinkedList<Customer*>::Node* node = customers.head; node != nullptr; node = node->next) delete node->data;
    customers.clear();
    products.clear();
    for (LinkedList<Counter*>::Node* node = counters.head; node != nullptr; node = node->next) delete node->data;
    counters.clear();
    waitingRegular.clear();
    while (!expressQueue.isEmpty()) expressQueue.dequeue();
    setConstants(0, 0, 0, 0, 0);
    now = 0;
    nextTransactionNumber = 1;
    rejectedUnits = 0;
}
