#include "Event.h"

Event::Event(EventType eventType, int eventTimestamp)
    : type(eventType), timestamp(eventTimestamp), customer(0), customerId(-1),
    productId(-1), price(0), stock(0), quantity(0),
    sortKey(SortKey::Price), sortOrder(SortOrder::Ascending), processed(false)
{
}
