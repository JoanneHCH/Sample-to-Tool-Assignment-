#ifndef MATCHER_H
#define MATCHER_H

#include <vector>
#include <map>
#include <string>
#include <utility>
#include "structs.h"

void assignSamples(const std::vector<Tool>& tools,
                   const std::vector<Sample>& samples,
                   std::map<std::string, std::vector<std::pair<std::string, int>>>& assignments);

int computeDotProduct(const std::unordered_map<std::string, int>& sampleNeeds,
                      const std::unordered_map<std::string, int>& toolMetrics);

#endif