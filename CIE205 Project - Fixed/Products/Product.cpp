#include "Product.h"

Product::Product(int productId, const std::string& productName,
                 const std::string& productCategory, int price, int initialStock)
    : id(productId), name(productName), category(productCategory),
      unitPrice(price), stock(initialStock)
{
}
