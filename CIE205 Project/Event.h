#pragma once
#ifndef CIE205_EVENT_H
#define CIE205_EVENT_H

#include <string>

class Customer;

enum class EventType
{
    CheckIn, Leave, Urgent, AddProduct, DeleteProduct, UpdateProduct,
    RestockProduct, FindById, FindByName, SortReport, Undo
};

enum class SortKey { Price, Stock };
enum class SortOrder { Ascending, Descending };

// One input event. Only fields relevant to its type are populated.
struct Event
{
    EventType type;
    int timestamp;
    Customer* customer; // Non-null only for CheckIn; owned by Simulation.
    int customerId;
    int productId;
    int price;
    int stock;
    int quantity;
    std::string name;
    std::string category;
    SortKey sortKey;
    SortOrder sortOrder;

    Event(EventType eventType, int eventTimestamp);
};

#endif
