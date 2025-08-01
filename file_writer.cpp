#include <fstream>
#include <iostream>
#include "file_writer.h"

using namespace std;

// Write the output to a file 
void writeOutputToFile(const string& filename,
                       const map<string, vector<pair<string, int>>>& assignments) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cerr << "Failed to open output file: " << filename << endl;
        return;
    }

    for (const auto& [toolId, samples] : assignments) {
        outFile << toolId << ": ";
        for (const auto& [sampleId, fit] : samples) {
            outFile << sampleId << "(" << fit << ") ";
        }
        outFile << "\n";
    }

    outFile.close();
    cout << "Output written to " << filename << endl;
}