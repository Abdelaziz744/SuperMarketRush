#include "InputOutput.h"
#include <fstream>
#include <sstream>

InputData::InputData()
    : numberOfCounters(0), paymentDuration(0), baggingDuration(0),
      expressPerItemDuration(0), standardPerItemDuration(0),
      autoEscalationTime(0), numberOfProducts(0), numberOfEvents(0),
      counters(nullptr), products(nullptr) {}

InputData::~InputData() {
    delete[] counters;
    delete[] products;
}

bool InputOutput::loadInput(const std::string& fileName, InputData& data,
                            std::string& errorMessage) {
    std::ifstream input(fileName.c_str());
    if (!input.is_open()) {
        errorMessage = "Could not open input file: " + fileName;
        return false;
    }

    if (!(input >> data.numberOfCounters >> data.paymentDuration
                >> data.baggingDuration >> data.expressPerItemDuration
                >> data.standardPerItemDuration) || data.numberOfCounters < 0) {
        errorMessage = "Invalid first line (N PAY BAG PE PS).";
        return false;
    }

    data.counters = new CounterInput[data.numberOfCounters];
    for (int i = 0; i < data.numberOfCounters; ++i) {
        if (!(input >> data.counters[i].type >> data.counters[i].openTime
                    >> data.counters[i].breakAfter
                    >> data.counters[i].breakDuration)) {
            errorMessage = "Invalid counter record.";
            return false;
        }
    }

    if (!(input >> data.autoEscalationTime >> data.numberOfProducts) ||
        data.numberOfProducts < 0) {
        errorMessage = "Invalid AutoE or product count.";
        return false;
    }

    data.products = new Product[data.numberOfProducts];
    for (int i = 0; i < data.numberOfProducts; ++i) {
        Product& p = data.products[i];
        if (!(input >> p.id >> p.name >> p.category >> p.price >> p.stock)) {
            errorMessage = "Invalid initial product record.";
            return false;
        }
    }

    if (!(input >> data.numberOfEvents) || data.numberOfEvents < 0) {
        errorMessage = "Invalid event count.";
        return false;
    }

    std::string line;
    std::getline(input, line); // consume the remainder of the count line
    for (int i = 0; i < data.numberOfEvents; ++i) {
        if (!std::getline(input, line)) {
            errorMessage = "The file ended before all event lines were read.";
            return false;
        }
        if (line.empty()) { --i; continue; }
        data.rawEvents.enqueue(line);
    }

    return true;
}
