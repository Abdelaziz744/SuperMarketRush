#ifndef CIE205_PRODUCT_H
#define CIE205_PRODUCT_H

#include <string>

// Initial catalogue record. Inventory behavior belongs to the later checkpoint.
struct Product
{
    int id;
    std::string name;
    std::string category;
    int unitPrice;
    int stock;

    Product(int productId, const std::string& productName,
            const std::string& productCategory, int price, int initialStock);
};

#endif
