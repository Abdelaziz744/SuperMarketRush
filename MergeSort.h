#ifndef MERGE_SORT_H
#define MERGE_SORT_H
#include "Product.h"

enum class SortKey { Price, Stock };
enum class SortOrder { Ascending, Descending };

class ProductMergeSort {
public:
    // Sorts an array of pointers; Product objects and catalogue order are untouched.
    static void sort(Product** products, int count, SortKey key, SortOrder order);
private:
    static bool comesBefore(const Product* a, const Product* b,
                            SortKey key, SortOrder order);
    static void mergeSort(Product** a, Product** temp, int left, int right,
                          SortKey key, SortOrder order);
    static void merge(Product** a, Product** temp, int left, int mid, int right,
                      SortKey key, SortOrder order);
};
#endif
