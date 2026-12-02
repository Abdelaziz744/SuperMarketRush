#include "ProductReport.h"
#include "ProductSorter.h"

Product** ProductReport::buildSortedArray(const ProductCatalog& catalog,
    char key, bool ascending, int& count)
{
    count = 0;
    const LinkedList<Product*>::Node* current = catalog.getHead();

    while (current != nullptr)
    {
        count++;
        current = current->next;
    }

    if (count == 0)
    {
        return nullptr;
    }
    Product** sortedProducts = new Product*[count];
    current = catalog.getHead();
    int index = 0;

    while (current != nullptr)
    {
        sortedProducts[index] = current->data;
        index++;
        current = current->next;
    }
    mergeSort(sortedProducts, count, ProductComparator(key, ascending));

    return sortedProducts;
}
