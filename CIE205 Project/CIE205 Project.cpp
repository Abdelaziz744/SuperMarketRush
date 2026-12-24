#include <iostream>
#include <string>

#include "IO/FileLoader.h"
#include "Simulation/Simulation.h"
#include "IO/ConsoleView.h"
#include "Customers/EscalationManager.h"

static bool askInteractiveMode()
{
    std::string choice;

    while (true)
    {
        std::cout << "Select run mode:\n";
        std::cout << "  1. Silent mode (write output file only)\n";
        std::cout << "  2. Interactive mode (step-by-step snapshot)\n";
        std::cout << "Enter choice (1 or 2): ";

        if (!std::getline(std::cin, choice))
        {
            return false;
        }

        if (choice == "1" || choice == "s" || choice == "S")
        {
            return false;
        }

        if (choice == "2" || choice == "i" || choice == "I")
        {
            return true;
        }

        std::cout << "Invalid choice. Please enter 1 or 2.\n\n";
    }
}

int main()
{
    const char* inputFilePath = "C:\Fall 2026\CIE205\Checkpoint2_Team4_Submission.zip\test_cases\inputs\Text_File_1";
    const std::string outputFilePath = "output.txt";

    Simulation simulation;
    FileLoader loader;
    std::string error;

    if (!loader.load(inputFilePath, simulation, error))
    {
        std::cerr << "Error loading file: " << error << '\n';
        return 1;
    }

    bool interactiveMode = askInteractiveMode();

    std::cout << "Loaded: "
        << simulation.productCount() << " products, "
        << simulation.counterCount() << " counters, "
        << simulation.customerCount() << " customers, "
        << simulation.eventCount() << " events.\n";
    std::cout << "Mode: " << (interactiveMode ? "Interactive" : "Silent") << '\n';
    if (!simulation.run(outputFilePath, interactiveMode, error))
    {
        std::cerr << "Error running simulation: " << error << '\n';
        return 1;
    }
    std::cout << "Output written to " << outputFilePath << '\n';
    return 0;
}
