#pragma once
#ifndef CIE205_CUSTOMER_H
#define CIE205_CUSTOMER_H

#include "../DataStructures/LinkedList.h"
#include "../Cartline/CartLine.h"

enum class CustomerType { Regular, Express };
enum class CustomerState { Waiting, InService, Done, Left, Unserved, Undone };

class Customer
{
public:
    int id;
    CustomerType type;
    CustomerType checkInType;
    int checkInTime;
    int numberOfItems;
    CustomerState state;
    bool wasAutomaticallyEscalated;
    bool wasManuallyEscalated;
    int escalationTime;
    int counterId;
    int serviceStartTime;
    int finishTime;
    int waitingTime;
    int serviceTime;
    int acceptedItemCount;
    int rejectedUnits;
    int billTotal;
    LinkedList<CartLine> cart;
    LinkedList<FulfilledLine> acceptedLines;

    Customer(int customerId, CustomerType customerType, int checkInTimestamp);
    bool addCartLine(int productId, int quantity);
};

#endif
