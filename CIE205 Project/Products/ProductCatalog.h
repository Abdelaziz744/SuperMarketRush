#pragma once

#include <string>
#include "../DataStructures/LinkedList.h"
#include "Product.h"

using namespace std;

class ProductCatalog
{
private:
    LinkedList<Product*> products;

public:
    ~ProductCatalog();

    bool addProduct(int id, string name, string category,
        int price, int stock);
    // Takes ownership of product when it returns true.
    bool addProduct(Product* product);

    Product* findById(int id);
    Product* findByName(string name);

    int size() const;
    void clear();
    const LinkedList<Product*>::Node* getHead() const;
};
