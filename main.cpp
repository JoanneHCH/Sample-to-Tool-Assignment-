#include <iostream>
#include "parser.h"
#include "matcher.h"
#include "file_writer.h"

using namespace std;

int main() {
    vector<Tool> tools;
    vector<Sample> samples;
    map<string, vector<pair<string, int>>> assignments;

    string inputFile = "input.txt";
    string outputFile = "output.txt";

    if (!parseInputFile(inputFile, tools, samples)) {
        return 1;
    }

    assignSamples(tools, samples, assignments);
    writeOutputToFile(outputFile, assignments);

    return 0;
}