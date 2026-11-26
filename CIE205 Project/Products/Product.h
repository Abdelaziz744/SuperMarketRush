#pragma once
#include <string>
using namespace std;

class Product
{
private:
    int id;
    string name;
    string category;
    int unitPrice;
    int stock;

public:
    Product(int productId, string productName, string productCategory,
        int price, int startingStock);

    int getId() const;
    string getName() const;
    string getCategory() const;
    int getUnitPrice() const;
    int getStock() const;
};