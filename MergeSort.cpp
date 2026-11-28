#include "MergeSort.h"

bool ProductMergeSort::comesBefore(const Product* a, const Product* b,
                                   SortKey key, SortOrder order) {
    int av = (key == SortKey::Price) ? a->price : a->stock;
    int bv = (key == SortKey::Price) ? b->price : b->stock;
    if (av != bv)
        return order == SortOrder::Ascending ? av < bv : av > bv;
    return a->id < b->id; // ID tie-break is ascending in both sort directions.
}

void ProductMergeSort::merge(Product** a, Product** temp, int left, int mid,
                             int right, SortKey key, SortOrder order) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (comesBefore(a[i], a[j], key, order)) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (int x = left; x <= right; ++x) a[x] = temp[x];
}

void ProductMergeSort::mergeSort(Product** a, Product** temp, int left, int right,
                                 SortKey key, SortOrder order) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(a, temp, left, mid, key, order);
    mergeSort(a, temp, mid + 1, right, key, order);
    merge(a, temp, left, mid, right, key, order);
}

void ProductMergeSort::sort(Product** products, int count,
                            SortKey key, SortOrder order) {
    if (!products || count < 2) return;
    Product** temp = new Product*[count];
    mergeSort(products, temp, 0, count - 1, key, order);
    delete[] temp;
}
