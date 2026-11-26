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

    Product* findById(int id);
    Product* findByName(string name);

    const LinkedList<Product*>::Node* getHead() const;
};