#pragma once
#include <string>
#include "../DataStructures/LinkedList.h"
#include "../Products/Product.h"
struct CustomerRecord
{
    int finishTime;
    int id;
    int checkInTime;
    int waitTime;
    int serviceTime;
    int items;      
    int total;      
    bool undone;    
};
struct SimulationStats
{
    int totalCustomers = 0;
    int expressCustomers = 0;     
    int regularCustomers = 0;      
    int unservedCustomers = 0;     
    int leftCustomers = 0;         
    int totalCounters = 0;
    int expressCounters = 0;
    int standardCounters = 0;
    int autoEscalatedCount = 0;    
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
    OutputWriter(const OutputWriter&) = delete;
    OutputWriter& operator=(const OutputWriter&) = delete;
    void addCustomerRecord(int finishTime, int id, int checkInTime, int waitTime,
        int serviceTime, int items, int total);

 
    bool markUndone(int customerId);
    void addLog(int t, const std::string& message);

    
    void addSortReport(int t, char key, bool ascending,
        Product** sortedProducts, int count);

    bool writeToFile(const std::string& filename, const SimulationStats& stats,
        Product** zeroStockProducts, int zeroStockCount);
};
