#pragma once
#include "../DataStructures/LinkedList.h"
#include "../Cartline/CartLine.h"

struct AcceptedLine
{int productId;
    int quantity;
    int unitPrice;};
class Transaction {
private:
    int transactionNumber;
    int customerId;
    int counterId;
    int finishTime;
    int billTotal;
    bool undone;
    LinkedList<AcceptedLine> acceptedLines;
public:
    Transaction(
        int transactionNumber,
        int customerId,
        int counterId,
        int finishTime);
    int getTransactionNumber();
    int getCustomerId();
    int getCounterId();
    int getFinishTime();
    int getBillTotal();
    void addAcceptedLine(const FulfilledLine& line);
    void addAcceptedLine(
        int productId,
        int quantity,
        int unitPrice);
    void markAsUndone();
    bool isUndone();
    LinkedList<AcceptedLine>::Node* getAcceptedLines();
};
