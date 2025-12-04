#pragma once

#include <string>
#include <vector>

namespace FileManager {
    bool fileExists(const std::string& filename);
    std::vector<std::string> readAllLines(const std::string& filename);
    void writeAllLines(const std::string& filename, 
                       const std::vector<std::string>& lines);
}