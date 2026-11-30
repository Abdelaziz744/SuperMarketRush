#pragma once
#include <string>
#include "../DataStructures/LinkedList.h"
#include "../Products/Product.h"

// ---------------------------------------------------------------------------
// OutputWriter
// Builds the output file in the required 4-part order:
//   1. Customer lines   2. Operations log   3. Sort reports   4. Statistics
//
// Design: the writer does NOT depend on Customer / Transaction / Counter.
// The simulation hands it plain values, so the team can change those classes
// without touching this module.
//
// Why buffering? The customer lines come FIRST in the file but are only known
// (and must be sorted by FT) at the end of the simulation, so everything is
// collected during the run and written once by writeToFile().
// ---------------------------------------------------------------------------

// One line of the "customer lines" section (summary of a finished customer).
struct CustomerRecord
{
    int finishTime;
    int id;
    int checkInTime;
    int waitTime;
    int serviceTime;
    int items;      // accepted items
    int total;      // bill total
    bool undone;    // true -> STATUS = UNDONE
};

// Numbers only the simulation knows. Everything else (served, average wait,
// average service, transactions, undone, revenue) is derived from the records.
struct SimulationStats
{
    int totalCustomers = 0;
    int expressCustomers = 0;      // as checked in
    int regularCustomers = 0;      // as checked in
    int unservedCustomers = 0;     // all cart lines rejected
    int leftCustomers = 0;         // Leave (L) event while waiting
    int totalCounters = 0;
    int expressCounters = 0;
    int standardCounters = 0;
    int autoEscalatedCount = 0;    // automatic escalation only
    int rejectedUnits = 0;
};

class OutputWriter
{
private:
    LinkedList<CustomerRecord*> records;
    LinkedList<std::string> operationsLog;
    LinkedList<std::string> sortReportLines;

public:
    OutputWriter();
    ~OutputWriter();

    // Not copyable (owns the records).
    OutputWriter(const OutputWriter&) = delete;
    OutputWriter& operator=(const OutputWriter&) = delete;

    // Call when a customer finishes service with at least one accepted item.
    void addCustomerRecord(int finishTime, int id, int checkInTime, int waitTime,
        int serviceTime, int items, int total);

    // Call on a successful Undo (Z). Returns false if the customer is unknown.
    bool markUndone(int customerId);

    // Adds "[t=<t>] <message>" to the operations log, e.g.
    //   addLog(5, "ADD 106 Cheese -> OK");
    //   addLog(14, "UNDO T1 (customer 2) -> OK");
    void addLog(int t, const std::string& message);

    // Call on a Sort (O) event. Formats the report immediately, so the array
    // can be deleted by the caller afterwards (see ProductReport).
    void addSortReport(int t, char key, bool ascending,
        Product** sortedProducts, int count);

    // Writes the whole file. zeroStockProducts may be nullptr when count = 0.
    // Returns false if the file cannot be opened.
    bool writeToFile(const std::string& filename, const SimulationStats& stats,
        Product** zeroStockProducts, int zeroStockCount);
};
