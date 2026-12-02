#include <iostream>
#include <string>

#include "FileLoader.h"
#include "Simulation.h"

int main(int argc, char* argv[])
{
    const char* inputFile = argc > 1 ? argv[1] : "input.txt";
    Simulation simulation;
    FileLoader loader;
    std::string error;

    if (!loader.load(inputFile, simulation, error))
    {
        std::cerr << "Input load failed: " << error << "\n";
        return 1;
    }

    // Checkpoint 1 stops after loading. The simulation loop is a Checkpoint 2 task.
    std::cout << "Checkpoint 1 data loaded. Counters: " << simulation.counterCount()
              << ", products: " << simulation.productCount()
              << ", customers: " << simulation.customerCount()
              << ", events: " << simulation.eventCount() << "\n";
    return 0;
}
