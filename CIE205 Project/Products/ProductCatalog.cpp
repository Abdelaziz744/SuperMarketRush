#include "ProductCatalog.h"

ProductCatalog::~ProductCatalog()
{
    clear();
}

bool ProductCatalog::addProduct(int id, string name, string category,
    int price, int stock)
{
    if (price <= 0 || stock < 0 || findById(id) != nullptr)
        return false;

    products.addLast(new Product(id, name, category, price, stock));
    return true;
}

bool ProductCatalog::addProduct(Product* product)
{
    if (product == nullptr || product->getUnitPrice() <= 0 ||
        product->getStock() < 0 || findById(product->getId()) != nullptr)
        return false;

    products.addLast(product);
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

bool ProductCatalog::removeById(int id)
{
    LinkedList<Product*>::Node* current = products.head;
    int index = 0;

    while (current != nullptr)
    {
        if (current->data->getId() == id)
        {
            delete current->data;
            return products.removeAt(index);
        }

        current = current->next;
        ++index;
    }

    return false;
}

bool ProductCatalog::updateProduct(int id, int newPrice, int newStock)
{
    Product* product = findById(id);

    if (product == nullptr)
    {
        return false;
    }

    return product->updatePriceAndStock(newPrice, newStock);
}

bool ProductCatalog::restockProduct(int id, int quantity)
{
    Product* product = findById(id);

    if (product == nullptr)
    {
        return false;
    }

    return product->restock(quantity);
}

bool ProductCatalog::restoreStockForUndo(int id, int quantity)
{
    Product* product = findById(id);

    if (product == nullptr)
    {
        return false;
    }

    return product->restoreStock(quantity);
}

void ProductCatalog::fulfillCart(const LinkedList<CartLine>& cart,
    LinkedList<FulfilledLine>& acceptedLines,
    int& acceptedItemCount, int& rejectedUnits, int& billTotal)
{
    acceptedLines.clear();
    acceptedItemCount = 0;
    rejectedUnits = 0;
    billTotal = 0;

    LinkedList<CartLine>::Node* current = cart.head;

    while (current != nullptr)
    {
        const int requested = current->data.quantity;
        Product* product = findById(current->data.productId);

        if (product == nullptr)
        {
            rejectedUnits += requested;
        }
        else
        {
            const int available = product->getStock();
            int accepted = (requested < available) ? requested : available;
            int rejected = requested - accepted;

            if (accepted > 0)
            {
                const int priceAtServiceStart = product->getUnitPrice();

                if (product->deductStock(accepted))
                {
                    acceptedLines.addLast(FulfilledLine(
                        product->getId(), accepted, priceAtServiceStart));

                    acceptedItemCount += accepted;
                    billTotal += accepted * priceAtServiceStart;
                }
                else
                {
                    rejected = requested;
                }
            }

            rejectedUnits += rejected;
        }

        current = current->next;
    }
}

int ProductCatalog::size() const
{
    int count = 0;
    const LinkedList<Product*>::Node* current = products.head;

    while (current != nullptr)
    {
        ++count;
        current = current->next;
    }

    return count;
}

void ProductCatalog::clear()
{
    LinkedList<Product*>::Node* current = products.head;

    while (current != nullptr)
    {
        delete current->data;
        current = current->next;
    }

    products.clear();
}

const LinkedList<Product*>::Node* ProductCatalog::getHead() const
{
    return products.head;
}
