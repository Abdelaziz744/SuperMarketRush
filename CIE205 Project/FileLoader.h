#pragma once
#include <string>
class Simulation;
class FileLoader
{
public:
    bool load(const char* fileName, Simulation& simulation, std::string& error) const;
};
