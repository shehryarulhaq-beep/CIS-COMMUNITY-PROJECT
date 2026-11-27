#pragma once
#include <string>

// Abstract base class: every data type (Event, Resource, Team, ...) is a Record.
// This lets SearchManager treat all of them the same way.
class Record {
public:
    virtual ~Record() = default;

    virtual std::string toCSV() const = 0;        // one line for the CSV file
    virtual void display() const = 0;             // print to console
    virtual std::string searchText() const = 0;   // all searchable text joined together
    virtual std::string typeName() const = 0;     // "Event", "Resource", ...
};
