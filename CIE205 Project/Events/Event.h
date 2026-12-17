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

struct Event
{
    EventType type;
    int timestamp;
    Customer* customer; 
    int customerId;
    int productId;
    int price;
    int stock;
    int quantity;
    std::string name;
    std::string category;
    SortKey sortKey;
    SortOrder sortOrder;
    bool processed;

    Event(EventType eventType, int eventTimestamp);
};

#endif
