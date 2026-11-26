#include "ProductCatalog.h"

ProductCatalog::~ProductCatalog()
{
    LinkedList<Product*>::Node* current = products.head;

    while (current != nullptr)
    {
        delete current->data;  
        current = current->next;
    }

}

bool ProductCatalog::addProduct(int id, string name, string category,
    int price, int stock)
{
    if (price <= 0 || stock < 0)
        return false;

    if (findById(id) != nullptr)
        return false;

    Product* newProduct = new Product(id, name, category, price, stock);
    products.addLast(newProduct);

    return true;
}

Product* ProductCatalog::findById(int id)
{
    LinkedList<Product*>::Node* current = products.head;

    while (current != nullptr)
    {
        if (current->data->getId() == id)
            return current->data;

        current = current->next;
    }

    return nullptr;
}

Product* ProductCatalog::findByName(string name)
{
    LinkedList<Product*>::Node* current = products.head;

    while (current != nullptr)
    {
        if (current->data->getName() == name)
            return current->data;

        current = current->next;
    }

    return nullptr;
}

const LinkedList<Product*>::Node* ProductCatalog::getHead() const
{
    return products.head;
}   