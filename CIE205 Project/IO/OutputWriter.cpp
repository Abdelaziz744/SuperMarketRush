#include "OutputWriter.h"
#include "../Products/ProductSorter.h"
#include <fstream>
#include <iomanip>

using std::string;
using std::to_string;

// Order of the customer lines: FT, then number of items, then ID (all ascending).
class RecordComparator
{
public:
    bool operator()(const CustomerRecord* a, const CustomerRecord* b) const
    {
        if (a->finishTime != b->finishTime)
        {
            return a->finishTime < b->finishTime;
        }

        if (a->items != b->items)
        {
            return a->items < b->items;
        }

        return a->id < b->id;
    }
};

OutputWriter::OutputWriter()
{
}

OutputWriter::~OutputWriter()
{
    // LinkedList frees its nodes, but not the records the nodes point to.
    LinkedList<CustomerRecord*>::Node* current = records.head;

    while (current != nullptr)
    {
        delete current->data;
        current = current->next;
    }
}

void OutputWriter::addCustomerRecord(int finishTime, int id, int checkInTime,
    int waitTime, int serviceTime, int items, int total)
{
    CustomerRecord* record = new CustomerRecord;
    record->finishTime = finishTime;
    record->id = id;
    record->checkInTime = checkInTime;
    record->waitTime = waitTime;
    record->serviceTime = serviceTime;
    record->items = items;
    record->total = total;
    record->undone = false;

    records.addLast(record);
}

bool OutputWriter::markUndone(int customerId)
{
    LinkedList<CustomerRecord*>::Node* current = records.head;

    while (current != nullptr)
    {
        if (current->data->id == customerId)
        {
            current->data->undone = true;
            return true;
        }

        current = current->next;
    }

    return false;
}

void OutputWriter::addLog(int t, const string& message)
{
    operationsLog.addLast("[t=" + to_string(t) + "] " + message);
}

void OutputWriter::addSortReport(int t, char key, bool ascending,
    Product** sortedProducts, int count)
{
    string header = "--- Sort Report (t=" + to_string(t) + "): ";
    header += (key == 'P') ? "price" : "stock";
    header += ascending ? ", ascending ---" : ", descending ---";
    sortReportLines.addLast(header);

    for (int i = 0; i < count; i++)
    {
        const Product* p = sortedProducts[i];

        sortReportLines.addLast(to_string(p->getId()) + " " + p->getName() + " "
            + to_string(p->getUnitPrice()) + " " + to_string(p->getStock()));
    }
}

bool OutputWriter::writeToFile(const string& filename, const SimulationStats& stats,
    Product** zeroStockProducts, int zeroStockCount)
{
    std::ofstream out(filename.c_str());

    if (!out.is_open())
    {
        return false;
    }

    // Copy the record POINTERS into an array and sort that (O(n log n)).
    int served = records.size();
    CustomerRecord** sorted = nullptr;

    if (served > 0)
    {
        sorted = new CustomerRecord*[served];
        LinkedList<CustomerRecord*>::Node* current = records.head;

        for (int i = 0; current != nullptr; i++)
        {
            sorted[i] = current->data;
            current = current->next;
        }

        mergeSort(sorted, served, RecordComparator());
    }

    // ---- Part 1: customer lines (also accumulate the derived statistics) ----
    long sumWait = 0;
    long sumService = 0;
    long revenue = 0;
    int undoneCount = 0;

    out << "FT ID CT WT ST ITEMS TOTAL STATUS\n";

    for (int i = 0; i < served; i++)
    {
        const CustomerRecord* r = sorted[i];

        out << r->finishTime << " " << r->id << " " << r->checkInTime << " "
            << r->waitTime << " " << r->serviceTime << " " << r->items << " "
            << r->total << " " << (r->undone ? "UNDONE" : "OK") << "\n";

        sumWait += r->waitTime;
        sumService += r->serviceTime;

        if (r->undone)
        {
            undoneCount++;
        }
        else
        {
            revenue += r->total;    // undone transactions are excluded
        }
    }

    delete[] sorted;    // the array only; the records are freed by the destructor

    // ---- Part 2: operations log ----
    out << "--- Operations Log ---\n";

    for (LinkedList<string>::Node* n = operationsLog.head; n != nullptr; n = n->next)
    {
        out << n->data << "\n";
    }

    // ---- Part 3: sort reports ----
    for (LinkedList<string>::Node* n = sortReportLines.head; n != nullptr; n = n->next)
    {
        out << n->data << "\n";
    }

    // ---- Part 4: statistics ----
    double avgWait = (served > 0) ? (double)sumWait / served : 0.0;
    double avgService = (served > 0) ? (double)sumService / served : 0.0;
    double autoPercent = (stats.regularCustomers > 0)
        ? 100.0 * stats.autoEscalatedCount / stats.regularCustomers : 0.0;

    out << "--- Statistics ---\n";
    out << "Customers: " << stats.totalCustomers << " [Express: "
        << stats.expressCustomers << ", Regular: " << stats.regularCustomers << "]\n";
    out << "Served: " << served << ", Unserved: " << stats.unservedCustomers
        << ", Left: " << stats.leftCustomers << "\n";
    out << "Counters: " << stats.totalCounters << " [Express: "
        << stats.expressCounters << ", Standard: " << stats.standardCounters << "]\n";
    out << std::fixed << std::setprecision(2);
    out << "Avg Wait = " << avgWait << ", Avg Service = " << avgService << "\n";
    out << std::setprecision(1);
    out << "Auto-escalated: " << stats.autoEscalatedCount << " (" << autoPercent
        << "% of Regular)\n";
    out << "Transactions: " << served << ", Undone: " << undoneCount
        << ", Revenue: " << revenue << "\n";
    out << "Rejected units: " << stats.rejectedUnits << "\n";

    out << "Zero-stock products: ";

    if (zeroStockCount == 0)
    {
        out << "none";
    }

    for (int i = 0; i < zeroStockCount; i++)
    {
        out << (i > 0 ? ", " : "") << zeroStockProducts[i]->getId() << " "
            << zeroStockProducts[i]->getName();
    }

    out << "\n";
    out.close();
    return true;
}
