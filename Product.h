#ifndef PRODUCT_H
#define PRODUCT_H
#include <string>

// Integration note: use the team's shared Product class in the final project.
// Sorting operates on Product* and never copies Product objects.
struct Product {
    int id;
    std::string name;
    std::string category;
    int price;
    int stock;

    Product() : id(0), price(0), stock(0) {}
};
#endif
