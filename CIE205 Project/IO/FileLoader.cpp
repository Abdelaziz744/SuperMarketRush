#include "FileLoader.h"

#include <fstream>

#include "../Customers/Customers.h"
#include "../Events/Event.h"
#include "../Products/Product.h"
#include "../Simulation/Simulation.h"

namespace
{
    bool readNonNegative(std::istream& input, int& value)
    {
        return static_cast<bool>(input >> value) && value >= 0;
    }

    bool productIdExists(Simulation& simulation, int id)
    {
        return simulation.products.findById(id) != 0;
    }

    bool customerIdExists(const Simulation& simulation, int id)
    {
        LinkedList<Customer*>::Node* node = simulation.customers.head;
        while (node != 0)
        {
            if (node->data->id == id) return true;
            node = node->next;
        }
        return false;
    }

    bool fail(Simulation& simulation, std::string& error, const char* message)
    {
        simulation.clear();
        error = message;
        return false;
    }
}

bool FileLoader::load(const char* fileName, Simulation& simulation, std::string& error) const
{
    simulation.clear();
    error.clear();
    std::ifstream input(fileName);
    if (!input)
    {
        error = "Could not open input file.";
        return false;
    }

    int counterTotal, pay, bag, pe, ps;
    if (!(input >> counterTotal >> pay >> bag >> pe >> ps) || counterTotal < 0 ||
        pay < 0 || bag < 0 || pe <= 0 || ps <= 0 || ps < pe)
        return fail(simulation, error, "Invalid constants or counter count on the first line.");

    for (int i = 0; i < counterTotal; ++i)
    {
        char typeCode;
        int openTime, breakAfter, breakDuration;
        if (!(input >> typeCode >> openTime >> breakAfter >> breakDuration) ||
            (typeCode != 'E' && typeCode != 'S') || openTime < 0 ||
            breakAfter <= 0 || breakDuration < 0)
            return fail(simulation, error, "Invalid counter record.");
        simulation.addCounter(typeCode == 'E' ? CounterType::Express : CounterType::Standard,
            openTime, breakAfter, breakDuration);
    }

    int autoEscalation, initialProductCount;
    if (!readNonNegative(input, autoEscalation) ||
        !readNonNegative(input, initialProductCount))
        return fail(simulation, error, "Invalid auto-escalation limit or product count.");

    simulation.setConstants(pay, bag, pe, ps, autoEscalation);

    for (int i = 0; i < initialProductCount; ++i)
    {
        int id, price, stock;
        std::string name, category;
        if (!(input >> id >> name >> category >> price >> stock) ||
            price <= 0 || stock < 0 || productIdExists(simulation, id))
            return fail(simulation, error, "Invalid or duplicate initial product record.");
        if (!simulation.addProduct(new Product(id, name, category, price, stock)))
            return fail(simulation, error, "Could not add initial product to the catalogue.");
    }

    int eventTotal;
    if (!readNonNegative(input, eventTotal))
        return fail(simulation, error, "Invalid event count.");

    int previousTimestamp = -1;
    for (int i = 0; i < eventTotal; ++i)
    {
        char code;
        if (!(input >> code))
            return fail(simulation, error, "Could not read event type.");
        Event* event = 0;

        if (code == 'C')
        {
            char typeCode;
            int timestamp;
            int id, lineCount;
            if (!(input >> typeCode >> timestamp >> id >> lineCount) || timestamp < 0 ||
                timestamp < previousTimestamp ||
                (typeCode != 'R' && typeCode != 'E') || id < 0 || lineCount < 0 ||
                customerIdExists(simulation, id))
                return fail(simulation, error, "Invalid or duplicate customer check-in event.");
            previousTimestamp = timestamp;
            Customer* customer = new Customer(id,
                typeCode == 'R' ? CustomerType::Regular : CustomerType::Express, timestamp);
            for (int line = 0; line < lineCount; ++line)
            {
                int productId, quantity;
                if (!(input >> productId >> quantity) || quantity <= 0)
                {
                    delete customer;
                    return fail(simulation, error, "Invalid cart line in check-in event.");
                }
                customer->addCartLine(productId, quantity);
            }
            simulation.addCustomer(customer);
            event = new Event(EventType::CheckIn, timestamp);
            event->customer = customer;
            event->customerId = id;
        }
        else
        {
            int timestamp;
            if (!(input >> timestamp) || timestamp < 0 || timestamp < previousTimestamp)
                return fail(simulation, error, "Invalid event or events are not sorted by timestamp.");
            previousTimestamp = timestamp;

            if (code == 'L' || code == 'U')
            {
                int id;
                if (!readNonNegative(input, id))
                    return fail(simulation, error, "Invalid Leave/Urgent event.");
                event = new Event(code == 'L' ? EventType::Leave : EventType::Urgent, timestamp);
                event->customerId = id;
            }
            else if (code == 'A')
            {
                int id, price, stock;
                std::string name, category;
                if (!(input >> id >> name >> category >> price >> stock) ||
                    price <= 0 || stock < 0)
                    return fail(simulation, error, "Invalid Add Product event.");
                event = new Event(EventType::AddProduct, timestamp);
                event->productId = id; event->name = name; event->category = category;
                event->price = price; event->stock = stock;
            }
            else if (code == 'D' || code == 'F')
            {
                int id;
                if (!(input >> id))
                    return fail(simulation, error, "Invalid Delete/Find event.");
                event = new Event(code == 'D' ? EventType::DeleteProduct : EventType::FindById, timestamp);
                event->productId = id;
            }
            else if (code == 'M')
            {
                int id, price, stock;
                if (!(input >> id >> price >> stock) || price <= 0 || stock < 0)
                    return fail(simulation, error, "Invalid Update Product event.");
                event = new Event(EventType::UpdateProduct, timestamp);
                event->productId = id; event->price = price; event->stock = stock;
            }
            else if (code == 'R')
            {
                int id, quantity;
                if (!(input >> id >> quantity) || quantity <= 0)
                    return fail(simulation, error, "Invalid Restock event.");
                event = new Event(EventType::RestockProduct, timestamp);
                event->productId = id; event->quantity = quantity;
            }
            else if (code == 'G')
            {
                std::string name;
                if (!(input >> name)) return fail(simulation, error, "Invalid Find by Name event.");
                event = new Event(EventType::FindByName, timestamp);
                event->name = name;
            }
            else if (code == 'O')
            {
                char key, order;
                if (!(input >> key >> order) || (key != 'P' && key != 'S') ||
                    (order != 'A' && order != 'D'))
                    return fail(simulation, error, "Invalid Sort Report event.");
                event = new Event(EventType::SortReport, timestamp);
                event->sortKey = key == 'P' ? SortKey::Price : SortKey::Stock;
                event->sortOrder = order == 'A' ? SortOrder::Ascending : SortOrder::Descending;
            }
            else if (code == 'Z')
                event = new Event(EventType::Undo, timestamp);
            else
                return fail(simulation, error, "Unknown event type.");
        }

        simulation.addEvent(event);
    }

    std::string extra;
    if (input >> extra)
        return fail(simulation, error, "Unexpected data after the declared events.");
    return true;
}