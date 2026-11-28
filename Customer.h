#ifndef CUSTOMER_H
#define CUSTOMER_H

// Integration note: if the team already has a Customer class, merge these
// fields into that shared class instead of defining Customer twice.
struct Customer {
    int id;
    char type;              // 'R' = Regular, 'E' = Express
    int checkInTime;
    int numberOfItems;
    bool escalated;
    bool serviceStarted;
    bool finished;

    Customer()
        : id(0), type('R'), checkInTime(0), numberOfItems(0),
          escalated(false), serviceStarted(false), finished(false) {}
};
#endif
