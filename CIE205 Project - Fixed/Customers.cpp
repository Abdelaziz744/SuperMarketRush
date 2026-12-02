#include "Customers.h"

Customer::Customer(int customerId, CustomerType customerType, int checkInTimestamp)
    : id(customerId), type(customerType), checkInType(customerType),
      checkInTime(checkInTimestamp), numberOfItems(0), state(CustomerState::Waiting),
      wasAutomaticallyEscalated(false), wasManuallyEscalated(false), escalationTime(-1)
{
}

bool Customer::addCartLine(int productId, int quantity)
{
    if (quantity <= 0)
        return false;
    cart.append(CartLine(productId, quantity));
    numberOfItems += quantity;
    return true;
}
