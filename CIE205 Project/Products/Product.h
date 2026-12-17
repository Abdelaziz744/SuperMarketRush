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
    bool updatePriceAndStock(int newPrice, int newStock);
    bool restock(int quantity);
    bool deductStock(int quantity);
    bool restoreStock(int quantity);
    bool deductStock(int quantity);
    bool restoreStock(int quantity);
};