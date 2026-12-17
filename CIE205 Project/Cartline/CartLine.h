#pragma once
#ifndef CIE205_CART_LINE_H
#define CIE205_CART_LINE_H

struct CartLine
{
    int productId;
    int quantity;

    CartLine(int id, int requestedQuantity);
};

struct FulfilledLine
{
    int productId;
    int quantity;
    int unitPrice;

    FulfilledLine(int id, int acceptedQuantity, int price)
        : productId(id), quantity(acceptedQuantity), unitPrice(price)
    {
    }
};

#endif