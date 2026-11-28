#ifndef INPUT_OUTPUT_H
#define INPUT_OUTPUT_H
#include <string>
#include "Queue.h"
#include "Product.h"

struct CounterInput {
    char type; // E or S
    int openTime;
    int breakAfter;
    int breakDuration;
};

struct InputData {
    int numberOfCounters;
    int paymentDuration;
    int baggingDuration;
    int expressPerItemDuration;
    int standardPerItemDuration;
    int autoEscalationTime;
    int numberOfProducts;
    int numberOfEvents;

    CounterInput* counters;
    Product* products;
    Queue<std::string> rawEvents;

    InputData();
    ~InputData();
    InputData(const InputData&) = delete;
    InputData& operator=(const InputData&) = delete;
};

class InputOutput {
public:
    // Loads the common project input format. Event lines are kept in a FIFO
    // queue, in file order, for the simulation/Event module to parse.
    static bool loadInput(const std::string& fileName, InputData& data,
                          std::string& errorMessage);
};
#endif
