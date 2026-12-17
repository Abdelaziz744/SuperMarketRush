#include "Transaction.h"

Transaction::Transaction(
    int transactionNumber,
    int customerId,
    int counterId,
    int finishTime)

    {this->transactionNumber = transactionNumber;
    this->customerId = customerId;
    this->counterId = counterId;
    this->finishTime = finishTime;
    this->billTotal = 0;
    this->undone = false;}

int Transaction::getTransactionNumber()
{
    return transactionNumber;}

int Transaction::getCustomerId()
{
    return customerId;}

int Transaction::getCounterId()
{
    return counterId;}

int Transaction::getFinishTime()
{
    return finishTime;}

int Transaction::getBillTotal()
{
    return billTotal;}

void Transaction::addAcceptedLine(
    int productId,
    int quantity,
    int unitPrice)

    {AcceptedLine line;
    line.productId = productId;
    line.quantity = quantity;
    line.unitPrice = unitPrice;
    acceptedLines.addLast(line);
    billTotal = billTotal + (quantity * unitPrice);}

void Transaction::addAcceptedLine(const FulfilledLine& line)
{
    addAcceptedLine(line.productId, line.quantity, line.unitPrice);
}
void Transaction::markAsUndone()
{
    undone = true;}

bool Transaction::isUndone()
{
    return undone;}

LinkedList<AcceptedLine>::Node* Transaction::getAcceptedLines()
{
    return acceptedLines.head;}
