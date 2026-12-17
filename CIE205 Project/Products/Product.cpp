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

bool Product::updatePriceAndStock(int newPrice, int newStock)
{
    if (newPrice <= 0 || newStock < 0)
    {
        return false;
    }

    unitPrice = newPrice;
    stock = newStock;
    return true;
}
bool Product::restock(int quantity)
{
    if (quantity <= 0)
    {
        return false;
    }

    stock += quantity;
    return true;
}

bool Product::deductStock(int quantity)
{
    if (quantity <= 0 || quantity > stock)
    {
        return false;
    }

    stock -= quantity;
    return true;
}

bool Product::restoreStock(int quantity)
{
    if (quantity <= 0)
    {
        return false;
    }

    stock += quantity;
    return true;
}