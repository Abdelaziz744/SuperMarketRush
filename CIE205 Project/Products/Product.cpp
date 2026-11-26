#include "Product.h"

Product::Product(int productId, string productName, string productCategory,
    int price, int startingStock)
{
    id = productId;
    name = productName;
    category = productCategory;
    unitPrice = price;
    stock = startingStock;
}

int Product::getId() const
{
    return id;
}

string Product::getName() const
{
    return name;
}

string Product::getCategory() const
{
    return category;
}

int Product::getUnitPrice() const
{
    return unitPrice;
}

int Product::getStock() const
{
    return stock;
}