#ifndef FILE_WRITER_H
#define FILE_WRITER_H

#include <string>
#include <map>
#include <vector>
#include <utility>

void writeOutputToFile(const std::string& filename,
                       const std::map<std::string, std::vector<std::pair<std::string, int>>>& assignments);

#endif