#pragma once
#include "Record.h"
#include <vector>

class Event : public Record {
    std::string id, title, date, time, venue, description;
public:
    static constexpr size_t FIELD_COUNT = 6;

    Event() = default;
    Event(const std::string& id, const std::string& title, const std::string& date,
          const std::string& time, const std::string& venue, const std::string& description);

    static std::string csvHeader();
    static bool fromFields(const std::vector<std::string>& f, Event& out);

    std::string toCSV() const override;
    void display() const override;
    std::string searchText() const override;
    std::string typeName() const override { return "Event"; }

    const std::string& getId() const { return id; }
    const std::string& getTitle() const { return title; }
    const std::string& getDate() const { return date; }
};
