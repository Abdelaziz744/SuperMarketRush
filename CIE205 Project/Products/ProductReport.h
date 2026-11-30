#pragma once
#include "ProductCatalog.h"

// ---------------------------------------------------------------------------
// ProductReport
// Produces the data of a Sort (O) event WITHOUT touching the catalogue:
// it only builds a temporary array of pointers to the existing products.
// ---------------------------------------------------------------------------
class ProductReport
{
public:
    // key       : 'P' = unit price, 'S' = stock
    // ascending : true = ascending, false = descending
    // count     : receives the number of products in the array
    //
    // Returns a new array of Product* sorted as requested (ties by Product ID),
    // or nullptr if the catalogue is empty.
    // The CALLER must delete[] the array. The products themselves must NOT be
    // deleted: they are still owned by the catalogue.
    static Product** buildSortedArray(const ProductCatalog& catalog,
        char key, bool ascending, int& count);
};
