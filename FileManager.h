#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Utils.h"

// Data layer: reads/writes CSV files.
// Written as templates so ONE implementation works for Event, Resource, Team,
// Announcement and Contact. Each of those classes only has to provide:
//     static csvHeader(), static fromFields(), toCSV(), FIELD_COUNT
class FileManager {
public:
    // Reads a CSV file into `out`. Returns false if the file can't be opened.
    // Bad lines (wrong number of fields) are skipped with a warning, not a crash.
    template <typename T>
    static bool load(const std::string& path, std::vector<T>& out) {
        std::ifstream in(path);
        if (!in.is_open()) return false;

        out.clear();
        std::string line;
        std::getline(in, line);                       // skip header row
        int lineNo = 1;
        while (std::getline(in, line)) {
            ++lineNo;
            if (!Utils::isNotEmpty(line)) continue;   // skip blank lines
            T item;
            if (T::fromFields(Utils::splitCSV(Utils::trim(line)), item))
                out.push_back(item);
            else
                std::cerr << "Warning: " << path << " line " << lineNo << " is malformed, skipped.\n";
        }
        return true;
    }

    // Overwrites the whole file with the given records.
    template <typename T>
    static bool save(const std::string& path, const std::vector<T>& items) {
        std::ofstream out(path);
        if (!out.is_open()) return false;
        out << T::csvHeader() << "\n";
        for (const T& item : items) out << item.toCSV() << "\n";
        return true;
    }

    // Adds one record to the end of the file (creates it with a header if missing).
    template <typename T>
    static bool append(const std::string& path, const T& item) {
        bool exists = std::ifstream(path).good();
        std::ofstream out(path, std::ios::app);
        if (!out.is_open()) return false;
        if (!exists) out << T::csvHeader() << "\n";
        out << item.toCSV() << "\n";
        return true;
    }
};
