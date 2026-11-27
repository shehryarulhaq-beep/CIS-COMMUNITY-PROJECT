#pragma once
#include "Record.h"
#include <vector>

class Team : public Record {
    std::string id, name, domain, description, contact;
public:
    static constexpr size_t FIELD_COUNT = 5;

    Team() = default;
    Team(const std::string& id, const std::string& name, const std::string& domain,
         const std::string& description, const std::string& contact);

    static std::string csvHeader();
    static bool fromFields(const std::vector<std::string>& f, Team& out);

    std::string toCSV() const override;
    void display() const override;
    std::string searchText() const override;
    std::string typeName() const override { return "Team"; }

    const std::string& getId() const { return id; }
    const std::string& getName() const { return name; }
};
