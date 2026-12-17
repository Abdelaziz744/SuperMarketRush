#include "Customers.h"

Customer::Customer(int customerId, CustomerType customerType, int checkInTimestamp)
    : id(customerId), type(customerType), checkInType(customerType),
    checkInTime(checkInTimestamp), numberOfItems(0), state(CustomerState::Waiting),
    wasAutomaticallyEscalated(false), wasManuallyEscalated(false), escalationTime(-1),
    counterId(-1), serviceStartTime(-1), finishTime(-1), waitingTime(0),
    serviceTime(0), acceptedItemCount(0), rejectedUnits(0), billTotal(0)
{
}

bool Customer::addCartLine(int productId, int quantity)
{
    if (quantity <= 0)
        return false;
    cart.addLast(CartLine(productId, quantity));
    numberOfItems += quantity;
    return true;
}
