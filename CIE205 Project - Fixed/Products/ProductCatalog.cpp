#include "ProductCatalog.h"

bool ProductCatalog::add(Product* product)
{
    if (product == 0 || findById(product->id) != 0)
        return false;
    products_.append(product);
    return true;
}

Product* ProductCatalog::findById(int id)
{
    LinkedList<Product*>::Node* node = products_.first();
    while (node != 0)
    {
        if (node->value->id == id)
            return node->value;
        node = node->next;
    }
    return 0;
}

const Product* ProductCatalog::findById(int id) const
{
    const LinkedList<Product*>::Node* node = products_.first();
    while (node != 0)
    {
        if (node->value->id == id)
            return node->value;
        node = node->next;
    }
    return 0;
}

void ProductCatalog::clear()
{
    LinkedList<Product*>::Node* node = products_.first();
    while (node != 0)
    {
        delete node->value;
        node = node->next;
    }
    products_.clear();
}
