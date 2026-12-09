#include <fstream>
#include <iostream>
using namespace std;
int main()
{
    const char* inputFilePath =
        R"(input.txt)";

    ifstream input(inputFilePath);
    if (!input)
    {
        cerr << "Could not open input file: " << inputFilePath << '\n';
        return 1;
    }

    cout << input.rdbuf();
    return 0;
}
