#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
#include <unordered_map>
#include <vector>

// Store the Tool data 
struct Tool { 
    std::string id;
    std::unordered_map<std::string, int> metrics;
};

// Store the Sample data
struct Sample {
    std::string id;
    std::unordered_map<std::string, int> needs;
    std::vector<std::string> preferences;
};

#endif