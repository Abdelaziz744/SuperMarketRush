#pragma once
#ifndef CIE205_CART_LINE_H
#define CIE205_CART_LINE_H

struct CartLine
{
    int productId;
    int quantity;

    CartLine(int id, int requestedQuantity);
};

#endif