#pragma once
#ifndef CIE205_FILE_LOADER_H
#define CIE205_FILE_LOADER_H

#include <string>

class Simulation;

class FileLoader
{
public:
    // Loads the Checkpoint 1 input format. On failure, leaves simulation empty.
    bool load(const char* fileName, Simulation& simulation, std::string& error) const;
};

#endif