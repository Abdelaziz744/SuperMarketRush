#pragma once
#include "Product.h"
template <typename T, typename Compare>
class MergeSorter
{
public:

    static void sort(T* arr, int n, Compare less)
    {
        if (arr == nullptr || n < 2)
        {
            return;
        }

        T* temp = new T[n];
        sortRange(arr, temp, 0, n - 1, less);
        delete[] temp;
    }

private:
    static void sortRange(T* arr, T* temp, int left, int right, Compare less)
    {
        if (left >= right)
        {
            return;
        }

        int mid = left + (right - left) / 2;

        sortRange(arr, temp, left, mid, less);
        sortRange(arr, temp, mid + 1, right, less);
        merge(arr, temp, left, mid, right, less);
    }

    static void merge(T* arr, T* temp, int left, int mid, int right, Compare less)
    {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right)
        {
          
            if (less(arr[j], arr[i]))
            {
                temp[k++] = arr[j++];
            }
            else
            {
                temp[k++] = arr[i++];
            }
        }

        while (i <= mid)
        {
            temp[k++] = arr[i++];
        }

        while (j <= right)
        {
            temp[k++] = arr[j++];
        }

        for (k = left; k <= right; k++)
        {
            arr[k] = temp[k];
        }
    }
};
template <typename T, typename Compare>
void mergeSort(T* arr, int n, Compare less)
{
    MergeSorter<T, Compare>::sort(arr, n, less);
}
class ProductComparator
{
private:
    char key;
    bool ascending;

public:
    ProductComparator(char sortKey, bool isAscending)
    {
        key = sortKey;
        ascending = isAscending;
    }

    bool operator()(const Product* a, const Product* b) const
    {
        int valueA = (key == 'P') ? a->getUnitPrice() : a->getStock();
        int valueB = (key == 'P') ? b->getUnitPrice() : b->getStock();

        if (valueA != valueB)
        {
            return ascending ? (valueA < valueB) : (valueA > valueB);
        }

        return a->getId() < b->getId();
    }
};
