#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include "structs.h"

bool parseInputFile(const std::string& filename, std::vector<Tool>& tools, std::vector<Sample>& samples);

#endif