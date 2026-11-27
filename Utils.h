#pragma once
#include <string>
#include <vector>

// Small helper functions shared by every module.
namespace Utils {
    std::vector<std::string> splitCSV(const std::string& line);   // handles "quoted, fields"
    std::string escapeCSV(const std::string& field);              // adds quotes if needed
    std::string trim(const std::string& s);
    std::string toLower(const std::string& s);
    bool containsIgnoreCase(const std::string& text, const std::string& keyword);

    // Validation helpers
    bool isNotEmpty(const std::string& s);
    bool isValidDate(const std::string& d);   // YYYY-MM-DD
    bool isValidTime(const std::string& t);   // HH:MM
}
