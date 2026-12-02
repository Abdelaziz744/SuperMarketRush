#pragma once
#include "ProductCatalog.h"
class ProductReport
{
public:
    static Product** buildSortedArray(const ProductCatalog& catalog,
        char key, bool ascending, int& count);
};
