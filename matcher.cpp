#include <unordered_map>
#include <queue>
#include <set>
#include <algorithm>
#include "matcher.h"

using namespace std;

//Compute dot product
int computeDotProduct(const unordered_map<string, int>& sampleNeeds,
                      const unordered_map<string, int>& toolMetrics) {
    return sampleNeeds.at("S") * toolMetrics.at("S") +
           sampleNeeds.at("A") * toolMetrics.at("A") +
           sampleNeeds.at("C") * toolMetrics.at("C");
}

// Assign samples to the tools
void assignSamples(const vector<Tool>& tools,
                   const vector<Sample>& samples,
                   map<string, vector<pair<string, int>>>& assignments) {
                    
    int toolCapacity = samples.size() / tools.size(); //The number of samples modulo the number of tools is zero.

    //Use 'unordered_map' instead of 'vector' here to stay in O(1) finding time when the IDs are not listed continuously in the output file.
    unordered_map<string, Tool> toolMap;
    for (const Tool& tool : tools) 
        toolMap[tool.id] = tool;

    unordered_map<string, Sample> sampleMap;
    for (const Sample& sample : samples) 
        sampleMap[sample.id] = sample;

    map<string, set<pair<int, string>>> toolAssignments;
    unordered_map<string, int> nextProposalIndex;
    queue<string> unassigned;

    for (const Sample& sample : samples) 
        unassigned.push(sample.id);

    while (!unassigned.empty()) {
        string sId = unassigned.front();
        unassigned.pop();

        Sample sample = sampleMap[sId];
        int pIndex = nextProposalIndex[sId]; //initial = 0

        int preferenceSize = sample.preferences.size();
        if (pIndex >= preferenceSize)
            continue;

        string toolId = sample.preferences[pIndex];
        nextProposalIndex[sId]++;

        Tool tool = toolMap[toolId];
        int fit = computeDotProduct(sample.needs, tool.metrics);

        set<pair<int, string>>& assignedSet = toolAssignments[toolId];

        int assignedSetSize = assignedSet.size();

        if (assignedSetSize < toolCapacity) {
            assignedSet.insert({fit, sId});
        } else {
            auto worst = assignedSet.begin();
            if (fit > worst->first) {
                string rejectedId = worst->second;
                assignedSet.erase(worst);
                assignedSet.insert({fit, sId});
                unassigned.push(rejectedId);
            } else {
                unassigned.push(sId);
            }
        }
    }

    for (const auto& [toolId, sampleSet] : toolAssignments) {
        vector<pair<string, int>> sorted;
        for (const auto& [fit, sId] : sampleSet) {
            sorted.push_back({sId, fit});
        }

        sort(sorted.begin(), sorted.end(), 
        [](const pair<string, int>& a, const pair<string, int>& b) {
            return a.second > b.second;
        });

        assignments[toolId] = sorted;
    }
}