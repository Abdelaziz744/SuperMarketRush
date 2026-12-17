#pragma once

#include <string>
#include "../DataStructures/LinkedList.h"
#include "Product.h"
#include "../Cartline/CartLine.h"

using namespace std;

class ProductCatalog
{
private:
    LinkedList<Product*> products;

public:
    ~ProductCatalog();

    bool addProduct(int id, string name, string category,
        int price, int stock);

    bool addProduct(Product* product);

    Product* findById(int id);
    Product* findByName(string name);
    bool removeById(int id);
    bool updateProduct(int id, int newPrice, int newStock);
    bool restockProduct(int id, int quantity);
    bool restoreStockForUndo(int id, int quantity);
    void fulfillCart(const LinkedList<CartLine>& cart,
        LinkedList<FulfilledLine>& acceptedLines,
        int& acceptedItemCount, int& rejectedUnits, int& billTotal);

    int size() const;
    void clear();
    const LinkedList<Product*>::Node* getHead() const;
};
