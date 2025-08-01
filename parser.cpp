#include <fstream>
#include <sstream>
#include <iostream>
#include "parser.h"

using namespace std;

//Read and store the input data from a file
bool parseInputFile(const string& filename, vector<Tool>& tools, vector<Sample>& samples) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Input file not found: " << filename << endl;
        return false;
    }

    string line;

    while (getline(file, line)) {
        istringstream ss(line);
        char type;
        ss >> type;

        if (type == 'T') { //If the line describes a tool
            Tool tool;
            ss >> tool.id;
            string token;

            //Metrics
            while (ss >> token) {
                string key = token.substr(0, token.find(':'));
                int value = stoi(token.substr(token.find(':') + 1));
                tool.metrics[key] = value;
            }

            tools.push_back(tool);
        } else if (type == 'M') { //If the line describes a material
            Sample sample;
            ss >> sample.id;
            string token;

            // Needs
            while (ss >> token && token.find(':') != string::npos) {
                string key = token.substr(0, token.find(':'));
                int value = stoi(token.substr(token.find(':') + 1));
                sample.needs[key] = value;
            }

            // Preferences
            string preferencesStr = token;
            
            stringstream pss(preferencesStr);
            string toolID;
            while (getline(pss, toolID, '>')) {
                sample.preferences.push_back(toolID);
            }

            samples.push_back(sample);
        }
    }

    return true;
}