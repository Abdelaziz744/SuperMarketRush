#ifndef CIE205_PRODUCT_CATALOG_H
#define CIE205_PRODUCT_CATALOG_H

#include "DataStructures/LinkedList.h"
#include "Product.h"

// Owns each Product object once. The linked list owns its nodes only.
class ProductCatalog
{
public:
    ProductCatalog() {}
    ~ProductCatalog() { clear(); }

    ProductCatalog(const ProductCatalog&) = delete;
    ProductCatalog& operator=(const ProductCatalog&) = delete;

    bool add(Product* product);
    Product* findById(int id);
    const Product* findById(int id) const;
    int size() const { return products_.size(); }
    bool empty() const { return products_.empty(); }
    LinkedList<Product*>::Node* first() { return products_.first(); }
    const LinkedList<Product*>::Node* first() const { return products_.first(); }
    void clear();

private:
    LinkedList<Product*> products_;
};

#endif
